// Generation speed on real prompts with an expert prefetcher beside llama.cpp
// (IMPROVEMENTS.md A1, A2, P1 - without touching llama.cpp itself).
//
// llama.cpp computes the experts on the CPU from its mmap; every missing page is a synchronous
// page fault, so the SSD runs at ~0.4 GB/s of its 4-6 (B1). Here the graph eval callback sees each
// layer's chosen experts (ffn_moe_topk-L) before the expert matmuls run and gets their bytes into
// the page cache first; llama.cpp's faults then hit the cache. The cache stays macOS's page cache,
// i.e. LRU, which the routing trace found best (C2).
//
// Modes (--mode):
//   none      no callback at all: the baseline
//   observe   callback on top-k only, no prefetch: the callback's own cost
//   madvise   madvise(MADV_WILLNEED) on the chosen experts' ranges (async hint, A2)
//   rdadvise  fcntl(F_RDADVISE) on the same ranges (async hint, A2)
//   pread     read the chosen experts not yet resident (mincore) in --threads threads, wait for
//             them, then let the layer run (A1)
// --predict K (with pread / madvise / rdadvise): at layer L's router input (hc_mixed, the second
//   record of the layer) run layer L+1's router on it and start fetching its top K experts, not
//   waiting (P1).
// --by-matrix: hints in compute order - all gate ranges, then all up, then all down (N3).
// --moe-cache MiB (with --gpu): llama.cpp's own SLRU expert cache on Metal, moe_cache_size (N1).
//   Hit rate goes to stderr at exit (llama_moe_cache: ...), counted over warmup + measured prompts.
//   --ubatch 8 with --ppl: perplexity through the cache (it serves only ubatches <= 32).
// --fixed (with any mode but none; observe = no fetching): a measuring tool - every layer uses
//   experts 0..9, so after the first token nothing is read from disk: token time = compute + host
//   (B5 "compute floor"). Output differs from the model's, PPL is meaningless with it.
// --extra-sync (with a callback): one more synchronized graph split per layer, to price the
//   callback's syncs (B5); changes nothing else.
// Prefill (task A6-A5): --batch N (longest prompt, default 4096) and --ubatch N (llama.cpp's piece
//   of the prompt per graph run, default 512; = prompt length runs it in one pass, A6);
//   --layer-read FRAC (pread for a prompt batch): a layer whose chosen experts are >= FRAC of 512 is
//   read whole, three expert tensors in 16 MB chunks (A5; 0 = off). --selftest checks that rule.
//   --layer-ahead N: a prompt batch of >= N tokens reads every layer whole and queues the next layer
//   in the background while this one computes (A5, two buffers).
//   --resident-once: a prompt batch asks mincore once per expert tensor, not once per expert range.
//   --no-offload: prompt batches compute the experts on the CPU instead of copying them to Metal.
//   Per prompt the .tsv gets disk GB (this process, proc_pid_rusage), CPU seconds, pool GB, wait s.
//
// Build: clang++ -std=c++17 -O2 -DACCELERATE_NEW_LAPACK stream_bench.cpp -framework Accelerate -Illama.cpp/include -Illama.cpp/ggml/include \
//   -Lllama.cpp/build/bin -lllama -lggml -lggml-base -Wl,-rpath,$PWD/llama.cpp/build/bin \
//   -o build/stream_bench
// Usage: build/stream_bench -m <first shard> -p data/trace_prompts.txt --mode pread [--predict 16]
//          [-n 64] [--prompts 1-4] [--warmup 0] [--threads 8] [-o results/stream-x/pread.tsv]
// Prints one JSON line: tokens, seconds and tok/s for prompt and generation, prefetch counters.

#include "ggml-backend.h"
#include "ggml.h"
#include "gguf.h"
#include "llama.h"

#include <Accelerate/Accelerate.h>

#include <fcntl.h>
#include <libproc.h>
#include <sys/resource.h>
#include <sys/mman.h>
#include <unistd.h>

#include <algorithm>
#include <cassert>
#include <cerrno>
#include <cmath>
#include <iterator>
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <fstream>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <thread>
#include <vector>

using clk = std::chrono::steady_clock;
static double secs(clk::time_point a, clk::time_point b) { return std::chrono::duration<double>(b - a).count(); }

struct Shard { int fd = -1; char * map = nullptr; size_t size = 0; };
struct Slice { int shard = -1; size_t off = 0, bytes = 0; };  // expert e is at off + e * bytes

static std::vector<Shard> shards;
static std::vector<std::array<Slice, 3>> exps;   // [layer][gate, up, down]
static std::vector<std::vector<float>> router;   // [layer][512 * 2560], row e = expert e
static std::vector<Slice> core;                  // every non-expert tensor read on each token
static int n_layer = 0, n_expert = 512, n_embd = 2560;
static size_t page = 16384;

// ---------- counters ----------
static std::atomic<long> c_ranges{0}, c_resident{0}, c_read_bytes{0}, c_pred_ranges{0};
static double t_wait = 0, t_predict = 0;

// ---------- read pool ----------
// Two queues: urgent (a layer's real experts, the layer waits for them) before background
// (predicted experts of the next layer). pending[L] counts layer L's reads not finished yet;
// a range already queued or in flight is not queued again, its layer just keeps waiting for it.
struct Job { size_t shard, off, len; int layer; };
struct Pool {
    std::mutex m;
    std::condition_variable cv, done;
    std::deque<Job> urgent, background;
    std::vector<int> pending;
    std::set<std::pair<size_t, size_t>> inflight;  // (shard, off)
    bool stop = false;
    std::vector<std::thread> ts;
    Pool(int n, int layers) : pending(layers, 0) {
        for (int i = 0; i < n; i++) ts.emplace_back([this] { run(); });
    }
    ~Pool() {
        { std::lock_guard<std::mutex> l(m); stop = true; }
        cv.notify_all();
        for (auto & t : ts) t.join();
    }
    void push(const Job & j, bool is_urgent) {
        {
            std::lock_guard<std::mutex> l(m);
            if (!inflight.insert({j.shard, j.off}).second) return;  // already coming
            pending[j.layer]++;
            (is_urgent ? urgent : background).push_back(j);
        }
        cv.notify_one();
    }
    bool queued(size_t s, size_t off) {
        std::lock_guard<std::mutex> l(m);
        return inflight.count({s, off}) > 0;
    }
    void promote(int layer) {  // the layer is needed now: its background reads jump the queue
        std::lock_guard<std::mutex> l(m);
        for (auto it = background.begin(); it != background.end();) {
            if (it->layer == layer) { urgent.push_back(*it); it = background.erase(it); }
            else ++it;
        }
    }
    void wait_layer(int layer) {
        std::unique_lock<std::mutex> l(m);
        done.wait(l, [&] { return pending[layer] == 0; });
    }
    void run() {
        std::vector<char> buf(16 << 20);  // one pread per job: an expert (<= 1 MB) or an A5 chunk
        for (;;) {
            Job j;
            {
                std::unique_lock<std::mutex> l(m);
                cv.wait(l, [this] { return stop || !urgent.empty() || !background.empty(); });
                if (stop && urgent.empty() && background.empty()) return;
                auto & q = urgent.empty() ? background : urgent;
                j = q.front(); q.pop_front();
            }
            for (size_t got = 0; got < j.len;) {
                size_t n = std::min(buf.size(), j.len - got);
                ssize_t r = pread(shards[j.shard].fd, buf.data(), n, (off_t) (j.off + got));
                if (r <= 0) break;
                got += r;
                c_read_bytes += r;
            }
            {
                std::lock_guard<std::mutex> l(m);
                inflight.erase({j.shard, j.off});
                pending[j.layer]--;
            }
            done.notify_all();
        }
    }
};

// ---------- options ----------
static std::string mode = "none";
// how this callback fetches: = mode, except "hybrid": pread for a prompt batch (many experts,
// waiting for all of them pays off: prefill 5.4 vs 4.3 tok/s) and rdadvise for one generated
// token (no wait, overlap inside the layer: 4.4 vs 3.2 tok/s), see IMPROVEMENTS.md A1/A2
static std::string method = "none";
static int predict_k = 0;
static Pool * pool = nullptr;
static std::vector<int> hc_seen;

// A5: when a prompt batch chose at least this share of a layer's experts, read the layer's three
// expert tensors whole, in chunks of layer_chunk bytes, instead of expert by expert. 0 = off.
static float layer_frac = 0;
static const size_t layer_chunk = 16 << 20;
static std::atomic<long> c_whole_layers{0};

static bool read_whole_layer(size_t n_chosen, int n_experts, float frac) {
    return frac > 0 && n_chosen >= frac * n_experts;
}

static bool resident(const Shard & s, size_t off, size_t len) {
    size_t a = off / page * page, e = (off + len + page - 1) / page * page;
    std::vector<char> vec((e - a) / page);
    if (mincore(s.map + a, e - a, vec.data()) != 0) return false;
    for (char v : vec) if (!(v & 1)) return false;
    return true;
}

// --resident-once: in a prompt batch ask mincore once per expert tensor of the layer (3 calls)
// instead of once per chosen range (~1500 calls, ~20% of a 512-token prefill by `sample`)
static bool resident_once = false, in_batch = false;

// The layer's three expert tensors whole, in layer_chunk pieces (A5). The pieces' offsets are the
// same on every call, so a piece already queued (an earlier read-ahead) is not queued again.
static void read_layer(int layer, bool urgent) {
    c_whole_layers++;
    for (int p = 0; p < 3; p++) {
        const Slice & sl = exps[layer][p];
        const Shard & sh = shards[sl.shard];
        for (size_t o = 0, total = sl.bytes * n_expert; o < total; o += layer_chunk) {
            size_t off = sl.off + o, len = std::min(layer_chunk, total - o);
            c_ranges++;
            if (pool->queued(sl.shard, off)) continue;
            if (resident(sh, off, len)) { c_resident++; continue; }
            pool->push({(size_t) sl.shard, off, len, layer}, urgent);
        }
    }
}

// --layer-ahead N: in a prompt batch of >= N tokens every layer is read whole, and the next layer
// is queued (background) as soon as this one's reads are, so it streams in while this layer computes
// (A5, two buffers). 0 = off.
static int layer_ahead = 0;

// N3, --by-matrix: hint in the order the CPU computes the layer - every expert's gate, then every
// up, then every down (the graph runs ffn_moe_gate, ffn_moe_up, ffn_moe_down; mul_mat_id walks
// experts by ascending id, as std::set does). Default: expert by expert (e1 gate, e1 up, e1 down, e2 ...)
static bool by_matrix = false;

static void fetch(int layer, const std::set<int> & ids, bool predicted) {
    if (method == "pread" && !predicted && read_whole_layer(ids.size(), n_expert, layer_frac)) {
        read_layer(layer, true);
        return;
    }
    std::array<std::vector<char>, 3> rv;  // page residency of each whole expert tensor, if asked
    std::array<size_t, 3> ra{};
    if (method == "pread" && !predicted && resident_once && in_batch)
        for (int p = 0; p < 3; p++) {
            const Slice & sl = exps[layer][p];
            size_t a = sl.off / page * page, e = (sl.off + sl.bytes * n_expert + page - 1) / page * page;
            rv[p].resize((e - a) / page);
            ra[p] = a;
            if (mincore(shards[sl.shard].map + a, e - a, rv[p].data()) != 0) rv[p].clear();  // fall back
        }
    auto is_resident = [&](int p, const Shard & sh, size_t off, size_t len) {
        if (rv[p].empty()) return resident(sh, off, len);
        for (size_t i = (off - ra[p]) / page; i <= (off + len - 1 - ra[p]) / page; i++)
            if (!(rv[p][i] & 1)) return false;
        return true;
    };
    auto one = [&](int e, int p) {
        const Slice & sl = exps[layer][p];
        const Shard & sh = shards[sl.shard];
        size_t off = sl.off + (size_t) e * sl.bytes, len = sl.bytes;
        (predicted ? c_pred_ranges : c_ranges)++;
        if (method == "madvise") {
            size_t a = off / page * page;
            madvise(sh.map + a, off + len - a, MADV_WILLNEED);
        } else if (method == "rdadvise") {
            struct radvisory ra = {(off_t) off, (int) len};
            fcntl(sh.fd, F_RDADVISE, &ra);
        } else if (method == "pread") {
            if (pool->queued(sl.shard, off)) return;  // a prediction is already reading it
            if (is_resident(p, sh, off, len)) { c_resident++; return; }
            pool->push({(size_t) sl.shard, off, len, layer}, !predicted);
        }
    };
    if (by_matrix) { for (int p = 0; p < 3; p++) for (int e : ids) one(e, p); }
    else for (int e : ids) for (int p = 0; p < 3; p++) one(e, p);
}

static int layer_of(const char * name, std::string * kind) {
    std::string s(name);
    auto d = s.rfind('-');
    if (d == std::string::npos || s.find_first_not_of("0123456789", d + 1) != std::string::npos || d + 1 == s.size()) {
        *kind = s;
        return -1;
    }
    *kind = s.substr(0, d);
    return std::stoi(s.substr(d + 1));
}

template <typename T>
static void rows(ggml_tensor * t, std::vector<T> & out) {  // row-wise copy (views may be strided)
    size_t rb = ggml_row_size(t->type, t->ne[0]);
    out.resize((size_t) t->ne[0] * t->ne[1]);
    bool host = t->buffer && ggml_backend_buffer_is_host(t->buffer);
    for (int64_t i = 0; i < t->ne[1]; i++) {
        if (host) memcpy(out.data() + i * t->ne[0], (char *) t->data + i * t->nb[1], rb);
        else ggml_backend_tensor_get(t, out.data() + i * t->ne[0], i * t->nb[1], rb);
    }
}

template <typename T>
static void write_rows(ggml_tensor * t, const std::vector<T> & in) {
    size_t rb = ggml_row_size(t->type, t->ne[0]);
    bool host = t->buffer && ggml_backend_buffer_is_host(t->buffer);
    for (int64_t i = 0; i < t->ne[1]; i++) {
        if (host) memcpy((char *) t->data + i * t->nb[1], in.data() + i * t->ne[0], rb);
        else ggml_backend_tensor_set(t, in.data() + i * t->ne[0], i * t->nb[1], rb);
    }
}

// Q1, dynamic top-k: keep a token's experts, heaviest first, until their weights sum to q1_thr;
// the rest get weight 0 and are pointed at the heaviest expert, so llama.cpp's expert matmul
// recomputes an expert already in memory instead of reading a new one. Kept weights renormalized.
static float q1_thr = 0;
static ggml_tensor * last_topk = nullptr;  // this layer's ffn_moe_topk (computed just before)
static std::atomic<long> c_q1_rows{0}, c_q1_kept{0};

// B5, --fixed: a measuring tool, not a mode - the router's choice is overwritten with experts
// 0..9 of every layer, so after the first token every expert is in the page cache and a token
// costs only compute + host (the "compute floor"). The model's output changes: no PPL for it.
static bool fixed = false;
// B5, --extra-sync: also request ffn_moe_weights_norm (and do nothing with it) - one more graph
// split and backend sync per layer; the time difference is the price of the callback's syncs.
static bool extra_sync = false;

static std::set<int> apply_q1(ggml_tensor * wt) {
    std::vector<float> w;
    std::vector<int32_t> ids;
    rows(wt, w);
    rows(last_topk, ids);
    const int k = (int) wt->ne[0];
    std::set<int> keep;
    for (int64_t r = 0; r < wt->ne[1]; r++) {
        float * wr = w.data() + r * k;
        int32_t * ir = ids.data() + r * k;
        std::vector<int> ord(k);
        for (int j = 0; j < k; j++) ord[j] = j;
        std::sort(ord.begin(), ord.end(), [&](int a, int b) { return wr[a] > wr[b]; });
        float cum = 0, kept_sum = 0;
        int n_keep = 0;
        for (int j : ord) {
            if (cum >= q1_thr) break;
            cum += wr[j]; kept_sum += wr[j]; n_keep++;
        }
        for (int jj = 0; jj < k; jj++) {
            int j = ord[jj];
            if (jj < n_keep) { wr[j] /= kept_sum; keep.insert(ir[j]); }
            else { wr[j] = 0; ir[j] = ir[ord[0]]; }
        }
        c_q1_rows++; c_q1_kept += n_keep;
    }
    write_rows(wt, w);
    write_rows(last_topk, ids);
    return keep;
}

static bool on_tensor(ggml_tensor * t, bool ask, void *) {
    std::string kind;
    int L = layer_of(t->name, &kind);
    bool want = kind == "ffn_moe_topk" || (predict_k > 0 && kind == "hc_mixed") ||
                ((q1_thr > 0 || extra_sync) && kind == "ffn_moe_weights_norm");
    if (ask || !want || L < 0) return want;
    method = mode != "hybrid" ? mode : (t->ne[1] > 1 ? "pread" : "rdadvise");
    in_batch = t->ne[1] > 1;
    if (kind == "ffn_moe_weights_norm") {
        if (q1_thr <= 0) return true;  // --extra-sync: requested only to split the graph once more
        std::set<int> ids = apply_q1(t);
        if (method == "pread") pool->promote(L);
        if (mode != "observe" && mode != "none") fetch(L, ids, false);
        if (method == "pread") {
            auto t0 = clk::now();
            pool->wait_layer(L);
            t_wait += secs(t0, clk::now());
        }
        return true;
    }
    if (kind == "hc_mixed") {
        // the 1st record of a layer is the mixer's input; predict only while generating (one
        // token): in a prompt batch the real experts are known anyway and a union of guesses
        // over every prompt token is gigabytes of wasted reads
        if (hc_seen[L]++ % 2 == 0 || L + 1 >= n_layer || t->ne[1] != 1) return true;
        auto t0 = clk::now();
        std::vector<float> x;
        rows(t, x);
        std::set<int> ids;
        std::vector<std::pair<float, int>> sc(n_expert);
        const auto & W = router[L + 1];
        std::vector<float> logit(n_expert);
        for (int64_t r = 0; r < t->ne[1]; r++) {
            const float * xr = x.data() + r * n_embd;
            // router of layer L+1 on layer L's input: one 512 x 2560 matrix-vector product
            // (Accelerate; the scalar loop it replaced cost ~65 ms per token over 47 layers)
            cblas_sgemv(CblasRowMajor, CblasNoTrans, n_expert, n_embd, 1.0f, W.data(), n_embd, xr, 1, 0.0f, logit.data(), 1);
            for (int e = 0; e < n_expert; e++) sc[e] = {logit[e], e};
            std::partial_sort(sc.begin(), sc.begin() + predict_k, sc.end(), [](auto & a, auto & b) { return a.first > b.first; });
            for (int k = 0; k < predict_k; k++) ids.insert(sc[k].second);
        }
        t_predict += secs(t0, clk::now());
        fetch(L + 1, ids, true);  // no wait: it runs under this layer's experts
        return true;
    }
    if (fixed) {  // B5: every token and layer uses experts 0..k-1
        std::vector<int32_t> top;
        rows(t, top);
        for (size_t i = 0; i < top.size(); i++) top[i] = (int32_t) (i % t->ne[0]);
        write_rows(t, top);
    }
    if (q1_thr > 0) { last_topk = t; return true; }  // fetched after Q1 trims the list
    std::vector<int32_t> top;
    rows(t, top);
    std::set<int> ids(top.begin(), top.end());
    if (method == "pread") pool->promote(L);
    if (method == "pread" && layer_ahead > 0 && t->ne[1] > 1 && t->ne[1] >= layer_ahead) {
        read_layer(L, true);
        // not the last layer: a prompt batch computes it for the last token only (10 experts)
        if (L + 2 < n_layer) read_layer(L + 1, false);
    } else fetch(L, ids, false);
    if (method == "pread") {
        auto t0 = clk::now();
        pool->wait_layer(L);  // only this layer's reads; the next layer's guesses keep going
        t_wait += secs(t0, clk::now());
    }
    return true;
}

static void load_layout(const std::string & first) {
    // shards: ...-00001-of-0000N.gguf
    auto pos = first.find("-00001-of-");
    int n = pos == std::string::npos ? 1 : std::stoi(first.substr(pos + 10, 5));
    std::map<std::string, std::pair<int, std::pair<size_t, size_t>>> where;  // name -> shard, off, size
    for (int i = 0; i < n; i++) {
        std::string path = first;
        if (n > 1) { char b[8]; snprintf(b, sizeof b, "%05d", i + 1); path.replace(pos + 1, 5, b); }
        gguf_init_params gp = {true, nullptr};
        gguf_context * g = gguf_init_from_file(path.c_str(), gp);
        if (!g) { fprintf(stderr, "cannot read %s\n", path.c_str()); exit(1); }
        for (int64_t k = 0; k < gguf_get_n_tensors(g); k++)
            where[gguf_get_tensor_name(g, k)] = {i, {gguf_get_data_offset(g) + gguf_get_tensor_offset(g, k), gguf_get_tensor_size(g, k)}};
        gguf_free(g);
        Shard s;
        s.fd = open(path.c_str(), O_RDONLY);
        s.size = (size_t) lseek(s.fd, 0, SEEK_END);
        s.map = (char *) mmap(nullptr, s.size, PROT_READ, MAP_SHARED, s.fd, 0);
        shards.push_back(s);
    }
    for (int L = 0;; L++) {
        auto key = [&](const char * p) { return "blk." + std::to_string(L) + "." + p + ".weight"; };
        if (!where.count(key("ffn_gate_exps"))) break;
        std::array<Slice, 3> a;
        const char * names[3] = {"ffn_gate_exps", "ffn_up_exps", "ffn_down_exps"};
        for (int p = 0; p < 3; p++) {
            auto & w = where[key(names[p])];
            a[p] = {w.first, w.second.first, w.second.second / n_expert};
        }
        exps.push_back(a);
        auto & r = where[key("ffn_gate_inp")];
        std::vector<float> W(r.second.second / sizeof(float));
        pread(shards[r.first].fd, W.data(), r.second.second, (off_t) r.second.first);
        router.push_back(std::move(W));
    }
    n_layer = (int) exps.size();
    hc_seen.assign(n_layer, 0);
    core.clear();
    for (auto & [name, w] : where) {
        bool expert = name.find("_exps.") != std::string::npos;
        bool rows_only = name == "per_layer_token_embd.weight" || name == "token_embd.weight";  // read by row
        if (!expert && !rows_only) core.push_back({w.first, w.second.first, w.second.second});
    }
}

// C1: the "core" (everything every token reads: attention, DeltaNet, routers, shared experts,
// output, norms) wired in RAM through our own mapping of the same files. Both mappings share
// the page cache's physical pages, so llama.cpp's mmap finds them resident and the expert
// stream can no longer evict them.
static double pin_core() {
    size_t total = 0, failed = 0;
    for (auto & c : core) {
        size_t a = c.off / page * page, len = c.off + c.bytes - a;
        if (mlock(shards[c.shard].map + a, len) == 0) total += len;
        else failed += len;
    }
    if (failed) fprintf(stderr, "mlock failed for %.2f GB (%s)\n", failed / 1e9, strerror(errno));
    return total / 1e9;
}

// Perplexity exactly as llama-perplexity scores it (tools/perplexity, n_ctx 512): windows of 512
// tokens, the last 255 predictions of each window scored, no BOS for this model. Lets Q1 and any
// other change of this driver be checked against the B4 reference (PPL 4.579, 8 chunks).
static double perplexity(llama_context * ctx, const llama_vocab * vocab, const std::string & path, int n_chunks) {
    std::ifstream f(path);
    std::string text((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    std::vector<llama_token> tok(text.size() + 16);
    int n = llama_tokenize(vocab, text.c_str(), (int) text.size(), tok.data(), (int) tok.size(), true, false);
    tok.resize(n);
    const int n_ctx = 512, first = n_ctx / 2, n_vocab = llama_vocab_n_tokens(vocab);
    n_chunks = std::min(n_chunks, n / n_ctx);
    double nll = 0;
    long count = 0;
    llama_batch b = llama_batch_init(n_ctx, 0, 1);
    for (int c = 0; c < n_chunks; c++) {
        llama_memory_clear(llama_get_memory(ctx), true);
        std::fill(hc_seen.begin(), hc_seen.end(), 0);
        b.n_tokens = n_ctx;
        for (int k = 0; k < n_ctx; k++) {
            b.token[k] = tok[c * n_ctx + k]; b.pos[k] = k; b.n_seq_id[k] = 1; b.seq_id[k][0] = 0;
            b.logits[k] = k >= first;
        }
        if (llama_decode(ctx, b) != 0) { fprintf(stderr, "ppl decode failed\n"); exit(1); }
        for (int k = first; k < n_ctx - 1; k++) {
            const float * lg = llama_get_logits_ith(ctx, k);
            double mx = lg[0];
            for (int v = 1; v < n_vocab; v++) mx = std::max(mx, (double) lg[v]);
            double se = 0;
            for (int v = 0; v < n_vocab; v++) se += std::exp(lg[v] - mx);
            nll += std::log(se) + mx - lg[tok[c * n_ctx + k + 1]];
            count++;
        }
        fprintf(stderr, "[%d] %.4f\n", c + 1, std::exp(nll / count));
    }
    llama_batch_free(b);
    return std::exp(nll / count);
}

int main(int argc, char ** argv) {
    std::string model_path, prompts_path, out_path, range = "1-4", ppl_path;
    int n_gen = 64, n_threads_io = 8, warmup = 0, n_cthreads = 4, ppl_chunks = 8, moe_cache_mib = 0, n_batch = 4096, n_ubatch = 512;
    bool pin = false, gpu = false, offload = true;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        auto next = [&]() { return std::string(i + 1 < argc ? argv[++i] : ""); };
        if (a == "-m") model_path = next();
        else if (a == "-p") prompts_path = next();
        else if (a == "-o") out_path = next();
        else if (a == "-n") n_gen = std::stoi(next());
        else if (a == "--mode") mode = next();
        else if (a == "--predict") predict_k = std::stoi(next());
        else if (a == "--threads") n_threads_io = std::stoi(next());
        else if (a == "--prompts") range = next();
        else if (a == "--warmup") warmup = std::stoi(next());
        else if (a == "--pin") pin = true;
        else if (a == "--gpu") gpu = true;
        else if (a == "--cthreads") n_cthreads = std::stoi(next());
        else if (a == "--q1") q1_thr = std::stof(next());
        else if (a == "--ppl") ppl_path = next();
        else if (a == "--chunks") ppl_chunks = std::stoi(next());
        else if (a == "--by-matrix") by_matrix = true;
        else if (a == "--fixed") fixed = true;
        else if (a == "--extra-sync") extra_sync = true;
        else if (a == "--moe-cache") moe_cache_mib = std::stoi(next());
        else if (a == "--batch") n_batch = std::stoi(next());
        else if (a == "--ubatch") n_ubatch = std::stoi(next());
        else if (a == "--layer-read") layer_frac = std::stof(next());
        else if (a == "--no-offload") offload = false;
        else if (a == "--resident-once") resident_once = true;
        else if (a == "--layer-ahead") layer_ahead = std::stoi(next());
        else if (a == "--selftest") {
            // A5 threshold: nothing chosen, everything chosen, exactly at and just under the threshold, off
            assert(!read_whole_layer(0, 512, 0.3f));
            assert(read_whole_layer(512, 512, 0.3f));
            assert(read_whole_layer(256, 512, 0.5f) && !read_whole_layer(255, 512, 0.5f));
            assert(!read_whole_layer(512, 512, 0));
            puts("selftest ok");
            return 0;
        }
        else { fprintf(stderr, "unknown argument %s\n", a.c_str()); return 1; }
    }
    page = (size_t) getpagesize();
    load_layout(model_path);
    auto tp = clk::now();
    double pinned_gb = pin ? pin_core() : 0, pin_s = secs(tp, clk::now());
    if (mode == "pread" || mode == "hybrid") pool = new Pool(n_threads_io, n_layer);

    llama_backend_init();
    auto mp = llama_model_default_params();
    mp.n_gpu_layers = 0;                  // default: everything on the CPU, from the mmap (B1: as fast as --cpu-moe)
    mp.load_mode = LLAMA_LOAD_MODE_MMAP;
    mp.use_extra_bufts = false;           // no repack (it copies experts into swap)
    // --gpu: the core on Metal (4.4 GB, under the 12.7 GB residency limit), experts on the CPU,
    // like llama.cpp's --cpu-moe; Metal cannot fault mmap pages in, the CPU can (CLAUDE.md)
    static llama_model_tensor_buft_override ov[2] = {{"_exps", nullptr}, {nullptr, nullptr}};
    if (gpu) {
        mp.n_gpu_layers = 999;
        ov[0].buft = ggml_backend_dev_buffer_type(ggml_backend_dev_by_type(GGML_BACKEND_DEVICE_TYPE_CPU));
        mp.tensor_buft_overrides = ov;
    }
    llama_model * model = llama_model_load_from_file(model_path.c_str(), mp);
    if (!model) { fprintf(stderr, "failed to load model\n"); return 1; }
    const llama_vocab * vocab = llama_model_get_vocab(model);
    auto cp = llama_context_default_params();
    cp.n_ctx = 4096;
    cp.n_batch = n_batch;    // the longest prompt that one llama_decode takes (A6)
    // llama.cpp runs the prompt through the graph in pieces of this many tokens (A6); --ubatch 8:
    // --ppl through the moe-cache path (it serves ubatches <= 32 only)
    cp.n_ubatch = n_ubatch;
    cp.n_threads = cp.n_threads_batch = n_cthreads;
    cp.moe_cache_size = (size_t) moe_cache_mib << 20;  // N1: llama.cpp's expert cache on Metal (needs --gpu)
    // by default a batch of >= 32 tokens runs the CPU-side expert matmuls (MUL_MAT_ID) on Metal,
    // copying the chosen experts into Metal buffers first (llama_context::sched_copy_experts), even
    // without --gpu; --no-offload keeps them on the CPU
    cp.op_offload = offload;
    if (mode != "none" || q1_thr > 0 || fixed) cp.cb_eval = on_tensor;
    llama_context * ctx = llama_init_from_model(model, cp);

    if (!ppl_path.empty()) {
        auto t0 = clk::now();
        double ppl = perplexity(ctx, vocab, ppl_path, ppl_chunks);
        printf("{\"mode\":\"%s\",\"q1\":%.2f,\"gpu\":%d,\"ppl\":%.4f,\"chunks\":%d,\"seconds\":%.1f,\"q1_mean_kept\":%.2f}\n",
               mode.c_str(), q1_thr, (int) gpu, ppl, ppl_chunks, secs(t0, clk::now()),
               c_q1_rows ? (double) c_q1_kept / c_q1_rows : 10.0);
        llama_free(ctx);  // Metal asserts at exit if its buffers are still alive
        llama_model_free(model);
        delete pool;
        return 0;
    }

    std::vector<std::string> prompts;
    {
        std::ifstream f(prompts_path);
        for (std::string line; std::getline(f, line);) {
            if (line.empty() || line[0] == '#') continue;
            std::string p;
            for (size_t i = 0; i < line.size(); i++) {
                if (line[i] == '\\' && i + 1 < line.size() && line[i + 1] == 'n') { p += '\n'; i++; }
                else p += line[i];
            }
            prompts.push_back(p);
        }
    }
    int lo = std::stoi(range.substr(0, range.find('-'))), hi = std::stoi(range.substr(range.find('-') + 1));
    FILE * tsv = out_path.empty() ? nullptr : fopen(out_path.c_str(), "w");
    if (tsv) fprintf(tsv, "prompt\tphase\tstep\ttokens\tseconds\tdisk_gb\tcpu_s\tpool_gb\twait_s\n");

    auto sp = llama_sampler_chain_default_params();
    llama_sampler * smpl = llama_sampler_chain_init(sp);
    llama_sampler_chain_add(smpl, llama_sampler_init_top_k(20));
    llama_sampler_chain_add(smpl, llama_sampler_init_top_p(0.8f, 1));
    llama_sampler_chain_add(smpl, llama_sampler_init_temp(0.7f));
    llama_sampler_chain_add(smpl, llama_sampler_init_dist(42));

    double pp_s = 0, tg_s = 0;
    long flt_maj_tg = 0, flt_min_tg = 0;  // page faults of this process while generating
    auto faults = [] { struct rusage u; getrusage(RUSAGE_SELF, &u); return std::make_pair((long) u.ru_majflt, (long) u.ru_minflt); };
    // prefill profile: this process's bytes from the disk (page faults, our reads and the kernel's
    // read-ahead for them), CPU time of all its threads, our pool's bytes and the layers' wait for it
    struct Use { double disk_gb, cpu_s, pool_gb, wait_s; };
    auto use = [] {
        rusage_info_v4 ri;
        proc_pid_rusage(getpid(), RUSAGE_INFO_V4, (rusage_info_t *) &ri);
        struct rusage u; getrusage(RUSAGE_SELF, &u);
        auto tv = [](timeval t) { return t.tv_sec + t.tv_usec / 1e6; };
        return Use{ri.ri_diskio_bytesread / 1e9, tv(u.ru_utime) + tv(u.ru_stime), c_read_bytes.load() / 1e9, t_wait};
    };
    Use pp_use{0, 0, 0, 0};
    long pp_n = 0, tg_n = 0;
    std::vector<int> order;
    for (int w = 0; w < warmup; w++) order.push_back(-1 - w);  // warmup prompts: from the end of the file
    for (int i = lo; i <= hi && i < (int) prompts.size(); i++) order.push_back(i);
    for (int oi : order) {
        bool measured = oi >= 0;
        int pi = measured ? oi : (int) prompts.size() + oi;
        llama_memory_clear(llama_get_memory(ctx), true);
        std::string text = "<|im_start|>user\n" + prompts[pi] + "<|im_end|>\n<|im_start|>assistant\n<think>\n\n</think>\n\n";
        std::vector<llama_token> tok(text.size() + 16);
        int n = llama_tokenize(vocab, text.c_str(), (int) text.size(), tok.data(), (int) tok.size(), false, true);
        tok.resize(n);
        std::fill(hc_seen.begin(), hc_seen.end(), 0);
        if (n > n_batch) { fprintf(stderr, "prompt %d: %d tokens > --batch %d\n", pi, n, n_batch); return 1; }
        auto u0 = use();
        auto t0 = clk::now();
        if (llama_decode(ctx, llama_batch_get_one(tok.data(), n)) != 0) { fprintf(stderr, "prompt decode failed\n"); return 1; }
        double s = secs(t0, clk::now());
        auto u1 = use();
        Use d{u1.disk_gb - u0.disk_gb, u1.cpu_s - u0.cpu_s, u1.pool_gb - u0.pool_gb, u1.wait_s - u0.wait_s};
        if (measured) {
            pp_s += s; pp_n += n;
            pp_use = {pp_use.disk_gb + d.disk_gb, pp_use.cpu_s + d.cpu_s, pp_use.pool_gb + d.pool_gb, pp_use.wait_s + d.wait_s};
        }
        if (tsv) fprintf(tsv, "%d\t0\t0\t%d\t%.4f\t%.3f\t%.2f\t%.3f\t%.3f\n", pi, n, s, d.disk_gb, d.cpu_s, d.pool_gb, d.wait_s);
        llama_sampler_reset(smpl);
        int steps = measured ? n_gen : 16;
        for (int k = 0; k < steps; k++) {
            llama_token id = llama_sampler_sample(smpl, ctx, -1);
            if (llama_vocab_is_eog(vocab, id) && !fixed) break;  // --fixed: garbage text, keep the length
            std::fill(hc_seen.begin(), hc_seen.end(), 0);
            auto f0 = faults();
            auto t1 = clk::now();
            if (llama_decode(ctx, llama_batch_get_one(&id, 1)) != 0) { fprintf(stderr, "decode failed\n"); return 1; }
            double ds = secs(t1, clk::now());
            auto f1 = faults();
            if (measured) { tg_s += ds; tg_n++; flt_maj_tg += f1.first - f0.first; flt_min_tg += f1.second - f0.second; }
            if (tsv) fprintf(tsv, "%d\t1\t%d\t1\t%.4f\t\t\t\t\n", pi, k, ds);
        }
        fprintf(stderr, "prompt %d done (%s)\n", pi, measured ? "measured" : "warmup");
    }
    if (tsv) fclose(tsv);
    printf("{\"mode\":\"%s\",\"predict\":%d,\"io_threads\":%d,\"pp_tokens\":%ld,\"pp_s\":%.2f,\"pp_tps\":%.3f,"
           "\"tg_tokens\":%ld,\"tg_s\":%.2f,\"tg_tps\":%.3f,\"ranges\":%ld,\"resident\":%ld,\"pred_ranges\":%ld,"
           "\"read_gb\":%.2f,\"wait_s\":%.2f,\"pp_disk_gb\":%.2f,\"pp_cpu_cores\":%.2f,\"pp_pool_gb\":%.2f,\"pp_wait_s\":%.2f,\"batch\":%d,\"ubatch\":%d,\"layer_read\":%.2f,\"offload\":%d,\"resident_once\":%d,\"layer_ahead\":%d,\"whole_layers\":%ld,\"predict_s\":%.2f,\"majflt_per_tok\":%.0f,\"minflt_per_tok\":%.0f,\"pinned_gb\":%.2f,\"pin_s\":%.1f,\"gpu\":%d,\"cthreads\":%d,\"q1\":%.2f,\"q1_mean_kept\":%.2f,"
           "\"by_matrix\":%d,\"fixed\":%d,\"moe_cache_mib\":%d}\n",
           mode.c_str(), predict_k, n_threads_io, pp_n, pp_s, pp_n / pp_s, tg_n, tg_s, tg_n / tg_s, c_ranges.load(),
           c_resident.load(), c_pred_ranges.load(), c_read_bytes.load() / 1e9, t_wait,
           pp_use.disk_gb, pp_use.cpu_s / std::max(1e-9, pp_s), pp_use.pool_gb, pp_use.wait_s, n_batch, n_ubatch, layer_frac, (int) offload, (int) resident_once, layer_ahead, c_whole_layers.load(), t_predict,
           (double) flt_maj_tg / std::max(1L, tg_n), (double) flt_min_tg / std::max(1L, tg_n), pinned_gb, pin_s, (int) gpu, n_cthreads, q1_thr,
           c_q1_rows ? (double) c_q1_kept / c_q1_rows : 10.0, (int) by_matrix, (int) fixed, moe_cache_mib);
    llama_sampler_free(smpl);
    llama_free(ctx);
    llama_model_free(model);
    delete pool;
    return 0;
}
