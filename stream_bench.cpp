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
// --predict K (with pread / madvise / rdadvise), P6: at layer L's top-k, after its real reads are
//   hinted, a worker thread runs the routers of layers L+1..L+D (--pred-depth D, default 1) on
//   layer L's router input (hc_mixed) and hints their top K experts' ranges minus the resident
//   ones, at most --pred-limit N per layer (default 30). Off the critical path (P1 ran it inside
//   the callback: ~40 ms per token).
// (P5, resident experts first in CPU mul_mat_id, was --resident-first: no gain, code kept at the
//  fork tag exp/P5-resident-first.)
// --no-expert-prefetch (fork, A11): no POSIX_MADV_WILLNEED on the expert tensors at model load.
// --hint-threads N (A12): the real experts' F_RDADVISE from N threads instead of the callback.
// (A14 --skip-resident K, no hint for experts used in the last K steps, and A15 --touch-threads N,
//  threads touching the layer's experts through llama.cpp's own mapping: no gain, code at the tag
//  exp/A14-A15-skip-touch.)
// --selftest: assert checks of the P6 range selection.
// The -o .tsv has the generated token ids (column token): compare two runs for bit-exactness.
// --by-matrix: hints in compute order - all gate ranges, then all up, then all down (N3).
// --moe-cache MiB (with --gpu): llama.cpp's own SLRU expert cache on Metal, moe_cache_size (N1).
//   Hit rate goes to stderr at exit (llama_moe_cache: ...), counted over warmup + measured prompts.
//   --ubatch 8 with --ppl: perplexity through the cache (it serves only ubatches <= 32).
// --fixed (with any mode but none; observe = no fetching): a measuring tool - every layer uses
//   experts 0..9, so after the first token nothing is read from disk: token time = compute + host
//   (B5 "compute floor"). Output differs from the model's, PPL is meaningless with it.
// --extra-sync (with a callback): one more synchronized graph split per layer, to price the
//   callback's syncs (B5); changes nothing else.
// --op-times FILE (B7): a measuring tool - times every graph node of the measured generation
//   steps (the callback asks for each node); per op / tensor / weight type: calls and ms per token,
//   weight MB per token -> FILE (.tsv). Slows the token by the per-node dispatch cost.
// JSON graphs_reused: llama.cpp graph reuse count (llama_perf_context n_reused).
// --tpool POLL (G11): attach a persistent ggml CPU threadpool (poll 0..100, llama-cli uses 50). B7 saw
//  no gain on a hot machine; re-measured cold in G11. (G11 also tried the pool's
//  thread priority and QOS_CLASS_USER_INTERACTIVE: no effect, flags dropped.) (B7's --repack-core: no gain, tag
//  exp/B7-tpool-repack-core.)
// Prefill (task A6-A5): --batch N (longest prompt, default 4096) and --ubatch N (llama.cpp's piece
//   of the prompt per graph run, default 2048 since G8-A6: a 2048-token prompt reads the experts once
//   instead of 4 times, x2 prefill; 4096 costs generation 4-5% - its Metal buffer is wired memory);
//   --layer-read FRAC (pread for a prompt batch): a layer whose chosen experts are >= FRAC of all is
//   read whole, three expert tensors in 16 MB chunks (A5; 0 = off). --selftest checks that rule.
//   --layer-ahead N: a prompt batch of >= N tokens reads every layer whole and queues the next layer
//   in the background while this one computes (A5, two buffers).
//   --resident-once: a prompt batch asks mincore once per expert tensor, not once per expert range.
//   --offload-core (G8, fork patch in ggml-backend.cpp): a batch of >= 32 tokens also runs the core's
//   matmuls on Metal - BLAS claims the core weights' host buffer and op_offload skipped them; one
//   token stays on the CPU, weights stay one copy (mmap, copied to Metal per ubatch).
//   --prefill-ctx (G12): each prompt runs in its own llama_context (--ubatch, --offload-core), which
//   is freed before the first generation step; the KV, DeltaNet and indexer state of sequence 0 moves
//   to the generation context (llama_state_seq_get/set_data). The generation context is made without
//   the G8 scheduler flag and with --gen-ubatch N (default = --ubatch): its compute buffers stay small.
//   The prompt's time (pp_s, tsv) includes creating, transferring and freeing.
//   --dialog FILE (D5): FILE has a second-turn question per line for the prompt of the same number
//   (-p). Per measured prompt: turn 1 (prompt + n tokens), then turn 2 = turn 1's tokens + generated
//   ids + "<|im_end|>" + the next user turn three ways - live (the state just stays), cached (memory
//   cleared, the state saved at the turn boundary restored from RAM) and full (everything recomputed
//   in one batch); one JSON line per dialog: time to the first token and the generated ids of each.
//   --no-offload: prompt batches compute the experts on the CPU instead of copying them to Metal.
//   Per prompt the .tsv gets disk GB (this process, proc_pid_rusage), CPU seconds, pool GB, wait s;
//   per generated step the token id (compare_runs.py checks two runs token by token).
// --show FILE: every token the model sees in a measured prompt, written to FILE (e.g. /dev/fd/3) as it
//   comes: the whole chat-templated prompt, then each sampled token, special ones (<|im_end|>) included.
//   --show-split: each token as [piece], newlines inside a piece as \n.
// Chat format from the GGUF's template: Flash-Next ChatML, or Qwen4 (system "Reasoning effort is set to off|high.").
// --think: thinking mode - the prompt ends with an open <think>\n (the chat template's default) and
//   sampling is the card's thinking setting (temp 1.0, top_p 0.95, top_k 20); default: empty think block,
//   temp 0.7, top_p 0.8.
// --logits-out FILE: each measured prompt's last-token logits, n_vocab floats (compare_runs.py).
// --step-logits FILE: the logits of every measured generation step (before its sampling), n_vocab
//   floats each; with --force REF.tsv the generated ids are taken from a reference run's .tsv, so two
//   runs' step logits compare on the same inputs (compare_runs.py a.logits b.logits).
// --bf16-neon (G9, fork): GGML_BF16_NEON=1 - NEON ggml_vec_dot_bf16 instead of the scalar loop.
// (G10 --rs-view: dropped in M1, upstream llama.cpp reads the DeltaNet state in place itself.)
// --ecores N (G16, fork): GGML_ECORES=N - N extra QOS_CLASS_UTILITY threads (E-cores) take row chunks
//   of the shared-chunk MUL_MAT nodes; outside the graph barriers, results bit-exact.
//   --ecores-mmid: GGML_ECORES_MMID=1 - also of the one-token MUL_MAT_ID (experts): floor -22% with 6,
//   but slower in hybrid, where experts come in through page faults (G16 report).
//
// Build: clang++ -std=c++17 -O2 -DACCELERATE_NEW_LAPACK stream_bench.cpp -framework Accelerate -Illama.cpp/include -Illama.cpp/ggml/include \
//   -Lllama.cpp/build/bin -lllama -lggml -lggml-base -Wl,-rpath,$PWD/llama.cpp/build/bin \
//   -o build/stream_bench
// Usage: build/stream_bench -m <first shard> -p data/trace_prompts.txt --mode pread [--predict 16]
//          [-n 64] [--prompts 1-4] [--warmup 0] [--threads 8] [-o results/stream-x/pread.tsv]
// Prints one JSON line: tokens, seconds and tok/s for prompt and generation, prefetch counters.

#include "ggml-backend.h"
#include "ggml-cpu.h"
#include "ggml.h"
#include "gguf.h"
#include "llama.h"

#include <Accelerate/Accelerate.h>

#include <fcntl.h>
#include <libproc.h>
#include <mach/mach.h>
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
#include <sstream>
#include <string>
#include <thread>
#include <vector>

using clk = std::chrono::steady_clock;
static double secs(clk::time_point a, clk::time_point b) { return std::chrono::duration<double>(b - a).count(); }

struct Shard { int fd = -1; char * map = nullptr; size_t size = 0; };
struct Slice { int shard = -1; size_t off = 0, bytes = 0; };  // expert e is at off + e * bytes

static std::vector<Shard> shards;
static std::vector<std::array<Slice, 3>> exps;   // [layer][gate, up, down]
static std::vector<const float *> router;        // [layer] -> n_expert x n_embd f32 in the shard mapping (core, pinned by --pin)
static std::vector<Slice> core;                  // every non-expert tensor read on each token
static int n_layer = 0, n_expert = 0, n_embd = 0;  // from the GGUF header (load_layout)
static size_t page = 16384;

// ---------- counters ----------
static std::atomic<long> c_ranges{0}, c_resident{0}, c_read_bytes{0}, c_pred_ranges{0};
// P6: predicted ranges skipped as resident, jobs dropped (worker busy) or late (layer already
// fetched), predicted experts hinted and those the layer's router then really chose
static std::atomic<long> c_pred_resident{0}, c_pred_dropped{0}, c_pred_late{0}, c_pred_experts{0}, c_pred_used{0};
static double t_wait = 0, t_fetch = 0;  // t_fetch: the callback's fetch() of the real experts (critical path)
static double t_gemv = 0, t_pick = 0, t_hint = 0;  // predictor thread: routers, residency checks, hints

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
static int predict_k = 0, pred_depth = 1, pred_limit = 30;
static Pool * pool = nullptr;
static std::vector<int> hc_seen;
static std::atomic<long> tok_seq{0};    // decode calls so far: with the layer, the position in the stream
static std::atomic<long> fetched_pos{-1};  // tok_seq * n_layer + L of the last layer whose real experts are hinted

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

// A12, --hint-threads N: the real experts' F_RDADVISE (~75 us each, ~480 per token = ~36 ms on the
// critical path, measured in P6) go from the callback to N threads; the callback only queues the
// layer's ranges and returns, so the layer's compute starts at once. Delays from queueing to the
// layer's first and last hint issued are summed to see whether the first pages now come later.
struct Hinter {
    struct R { int fd; off_t off; int len; clk::time_point t0; int edge; };  // edge: 1 first of layer, 2 last, 3 both
    std::mutex m;
    std::condition_variable cv;
    std::deque<R> q;
    bool stop = false;
    double busy_s = 0, first_s = 0, last_s = 0;
    long layers = 0;
    std::vector<std::thread> ts;
    explicit Hinter(int n) { for (int i = 0; i < n; i++) ts.emplace_back([this] { run(); }); }
    ~Hinter() {
        { std::lock_guard<std::mutex> l(m); stop = true; }
        cv.notify_all();
        for (auto & t : ts) t.join();
    }
    void push(std::vector<R> & rs) {
        if (rs.empty()) return;
        auto now = clk::now();
        for (auto & r : rs) { r.t0 = now; r.edge = 0; }
        rs.front().edge |= 1; rs.back().edge |= 2;
        { std::lock_guard<std::mutex> l(m); q.insert(q.end(), rs.begin(), rs.end()); layers++; }
        cv.notify_all();
    }
    void run() {
        for (;;) {
            R r;
            {
                std::unique_lock<std::mutex> l(m);
                cv.wait(l, [this] { return stop || !q.empty(); });
                if (q.empty()) return;  // stop and nothing left
                r = q.front(); q.pop_front();
            }
            auto t1 = clk::now();
            struct radvisory ra = {r.off, r.len};
            fcntl(r.fd, F_RDADVISE, &ra);
            auto t2 = clk::now();
            std::lock_guard<std::mutex> l(m);
            busy_s += secs(t1, t2);
            if (r.edge & 1) first_s += secs(r.t0, t1);
            if (r.edge & 2) last_s += secs(r.t0, t2);
        }
    }
};
static Hinter * hinter = nullptr;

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
    std::vector<Hinter::R> batch;  // A12: this layer's real rdadvise ranges for the hint threads
    auto one = [&](int e, int p) {
        const Slice & sl = exps[layer][p];
        const Shard & sh = shards[sl.shard];
        size_t off = sl.off + (size_t) e * sl.bytes, len = sl.bytes;
        (predicted ? c_pred_ranges : c_ranges)++;
        if (method == "madvise") {
            size_t a = off / page * page;
            madvise(sh.map + a, off + len - a, MADV_WILLNEED);
        } else if (method == "rdadvise") {
            if (hinter && !predicted) { batch.push_back({sh.fd, (off_t) off, (int) len, {}, 0}); return; }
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
    if (hinter) hinter->push(batch);
}

// P6 selection: experts in descending logit order -> their ranges (part 0..2 = gate, up, down)
// that are not resident, at most `limit` of them. Pure, so it is checked by --selftest.
template <typename Resident>
static std::vector<std::pair<int, int>> pick(const std::vector<int> & by_logit, int limit, Resident is_resident) {
    std::vector<std::pair<int, int>> out;
    for (int e : by_logit)
        for (int p = 0; p < 3; p++) {
            if ((int) out.size() >= limit) return out;
            if (!is_resident(e, p)) out.push_back({e, p});
        }
    return out;
}

// P6 (P1 redone off the critical path): at layer L's ffn_moe_topk, after fetch(L) has queued the
// real reads, the router input of layer L (hc_mixed, saved when it was computed) goes to this
// thread and the callback returns at once. The thread runs the routers of layers L+1..L+depth on
// it, takes the top K by logit and hints their ranges minus the resident ones, at most
// pred_limit ranges per layer, behind the real reads in the SSD queue. One job slot: a job not
// taken before the next one arrives is dropped; a layer whose real experts are already hinted
// is skipped.
struct Predictor {
    std::mutex m;
    std::condition_variable cv;
    bool has = false, stop = false;
    int layer = -1;
    long seq = 0;
    std::string how;
    std::vector<float> x;
    std::vector<std::set<int>> issued;  // [layer] experts hinted by prediction, guarded by m
    double busy_s = 0;                  // time spent predicting (worker thread)
    std::thread th;
    Predictor() : issued(n_layer) { th = std::thread([this] { run(); }); }
    ~Predictor() {
        { std::lock_guard<std::mutex> l(m); stop = true; }
        cv.notify_all();
        th.join();
    }
    void submit(int L, long s, const std::string & h, const std::vector<float> & in) {
        {
            std::lock_guard<std::mutex> l(m);
            if (has) c_pred_dropped++;
            layer = L; seq = s; how = h; x = in; has = true;
        }
        cv.notify_one();
    }
    int used(int L, const std::set<int> & real) {  // at the real top-k of L: how many were guessed
        std::lock_guard<std::mutex> l(m);
        int n = 0;
        for (int e : real) n += (int) issued[L].count(e);
        issued[L].clear();
        return n;
    }
    void run() {
        std::vector<float> in, logit(n_expert);
        std::vector<std::pair<float, int>> sc(n_expert);
        for (;;) {
            int L; long s; std::string h;
            {
                std::unique_lock<std::mutex> l(m);
                cv.wait(l, [this] { return stop || has; });
                if (stop) return;
                L = layer; s = seq; h = how; in.swap(x); has = false;
            }
            auto t0 = clk::now();
            for (int d = 1; d <= pred_depth && L + d < n_layer; d++) {
                const int T = L + d;
                if (s * n_layer + T <= fetched_pos.load()) { c_pred_late++; continue; }
                auto ta = clk::now();
                cblas_sgemv(CblasRowMajor, CblasNoTrans, n_expert, n_embd, 1.0f, router[T], n_embd, in.data(), 1, 0.0f, logit.data(), 1);
                for (int e = 0; e < n_expert; e++) sc[e] = {logit[e], e};
                std::partial_sort(sc.begin(), sc.begin() + predict_k, sc.end(), [](auto & a, auto & b) { return a.first > b.first; });
                auto tb = clk::now();
                std::vector<int> by_logit;
                for (int k = 0; k < predict_k; k++) by_logit.push_back(sc[k].second);
                auto off_of = [&](int e, int p) { const Slice & sl = exps[T][p]; return sl.off + (size_t) e * sl.bytes; };
                auto todo = pick(by_logit, pred_limit, [&](int e, int p) {
                    const Slice & sl = exps[T][p];
                    bool r = resident(shards[sl.shard], off_of(e, p), sl.bytes) || (h == "pread" && pool->queued(sl.shard, off_of(e, p)));
                    if (r) c_pred_resident++;
                    return r;
                });
                auto tc = clk::now();
                std::set<int> hinted;
                for (auto [e, p] : todo) {
                    const Slice & sl = exps[T][p];
                    size_t off = off_of(e, p);
                    if (h == "pread") pool->push({(size_t) sl.shard, off, sl.bytes, T}, false);
                    else if (h == "madvise") { size_t a = off / page * page; madvise(shards[sl.shard].map + a, off + sl.bytes - a, MADV_WILLNEED); }
                    else { struct radvisory ra = {(off_t) off, (int) sl.bytes}; fcntl(shards[sl.shard].fd, F_RDADVISE, &ra); }
                    c_pred_ranges++;
                    hinted.insert(e);
                }
                c_pred_experts += (long) hinted.size();
                std::lock_guard<std::mutex> l(m);
                t_gemv += secs(ta, tb); t_pick += secs(tb, tc); t_hint += secs(tc, clk::now());
                issued[T].insert(hinted.begin(), hinted.end());
            }
            std::lock_guard<std::mutex> l(m);
            busy_s += secs(t0, clk::now());
        }
    }
};
static Predictor * predictor = nullptr;
static std::vector<std::vector<float>> hc_x;  // [layer] router input of this token, saved for the predictor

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
static FILE * show = nullptr;  // --show FILE
static bool show_split = false;
static bool think = false;  // --think
static void show_tok(const llama_vocab * vocab, llama_token id) {
    char buf[256];
    int m = llama_token_to_piece(vocab, id, buf, sizeof buf, 0, true);
    std::string p(buf, m > 0 ? m : 0);
    if (show_split) {
        std::string e;
        for (char c : p) e += c == '\n' ? std::string("\\n") : std::string(1, c);
        p = "[" + e + "]" + (e.size() != p.size() ? "\n" : "");
    }
    fwrite(p.data(), 1, p.size(), show);
}
// B5, --extra-sync: also request ffn_moe_weights_norm (and do nothing with it) - one more graph
// split and backend sync per layer; the time difference is the price of the callback's syncs.
static bool extra_sync = false;
static std::string op_times_path;  // B7, --op-times FILE
static bool op_times = false;

// B7, --op-times FILE: a measuring tool - the callback asks for every graph node, so llama.cpp runs
// the graph one node per compute call and the time between two callbacks is that node's compute
// plus the per-call dispatch cost (the empty ops VIEW/RESHAPE/PERMUTE/TRANSPOSE measure that cost
// alone). Generation steps of measured prompts only. FILE gets one row per (op, node name, weight
// name and type), layer numbers stripped: calls and ms per token, weight MB per token (MUL_MAT_ID:
// only the used experts). The first node of a decode carries the host work before the graph runs
// (graph build or reuse, alloc, inputs); the time after the last node is its own row. Off by
// default; it also stops llama.cpp's CPU rms_norm+mul fusion (one node per compute call).
static bool op_active = false, op_first = false;
static clk::time_point op_last;
struct OpStat { long n = 0; double s = 0, bytes = 0; };
static std::map<std::string, OpStat> op_stats;

static std::string strip_layer(const char * name) {  // "blk.3.attn_q.weight" -> "attn_q.weight", "norm-3" -> "norm"
    std::string s(name);
    if (s.rfind("blk.", 0) == 0) s = s.substr(s.find('.', 4) + 1);
    std::string kind;
    layer_of(s.c_str(), &kind);
    return kind;
}

static void op_record(ggml_tensor * t) {
    auto now = clk::now();
    double dt = secs(op_last, now);
    op_last = now;
    if (!op_active) return;
    std::string key = std::string(ggml_op_desc(t)) + "\t" + strip_layer(t->name) + "\t";
    double bytes = 0;
    if (ggml_tensor * w = t->src[0]) {
        key += strip_layer(w->name) + "\t" + ggml_type_name(w->type);
        if (t->op == GGML_OP_MUL_MAT) bytes = (double) ggml_nbytes(w);
        if (t->op == GGML_OP_MUL_MAT_ID) bytes = (double) w->nb[2] * ggml_nelements(t->src[2]);  // used experts
        if (t->op == GGML_OP_GET_ROWS) bytes = (double) ggml_row_size(w->type, w->ne[0]) * ggml_nrows(t);
    } else key += "\t";
    if (op_first) { key = "HOST before the 1st node (+ that node)\t\t\t"; op_first = false; }
    OpStat & o = op_stats[key];
    o.n++; o.s += dt; o.bytes += bytes;
}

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

// G19, the cut as in the fork's common/expert-stream.cpp (G18): not at ffn_moe_topk itself - on Metal (a prompt
// batch) softmax -> argsort -> topk -> get_rows -> sum/clamp/div -> reshape is one fused kernel
// (GGML_METAL_FUSION_TOPK_MOE), and a cut inside it runs the chain unfused: other rounding, PPL 7.6777 -> 7.6789.
// The cut goes after the chain's last node, "ffn_moe_weights_norm-L (reshaped)", right before the expert matmuls;
// the ids are read from the layer's topk tensor seen earlier in the same graph. A model whose chain ends elsewhere
// is caught at its first MUL_MAT_ID on these ids before the callback ran: from then on the cut is at topk.
// --fixed and --q1 rewrite the top-k before the chain uses it: they always cut at topk.
static std::vector<ggml_tensor *> topk_of;  // [layer] this graph's ffn_moe_topk, nullptr once fetched
static bool cut_at_topk = false;

static ggml_tensor * chain_end_topk(ggml_tensor * t, int * L) {  // "ffn_moe_weights_norm-L (reshaped)" -> its topk
    int n = 0;
    if (sscanf(t->name, "ffn_moe_weights_norm-%d (reshaped)%n", L, &n) != 1 || n == 0 || t->name[n] ||
        *L < 0 || *L >= n_layer) return nullptr;
    return topk_of[*L];
}

static bool on_tensor(ggml_tensor * t, bool ask, void *) {
    std::string kind;
    int L = layer_of(t->name, &kind);
    ggml_tensor * end_topk = nullptr;  // set at the chain's end: the ids come from this layer's topk
    if (!cut_at_topk) {
        if (kind == "ffn_moe_topk" && L >= 0 && L < n_layer) {
            if (ask) topk_of[L] = t;
            kind.clear();  // not cut here
        } else if (ask && t->op == GGML_OP_MUL_MAT_ID) {
            for (auto & k : topk_of)
                if (k && t->src[2] == k) {
                    fprintf(stderr, "%s comes before the routing chain's end, cutting at ffn_moe_topk\n", t->name);
                    cut_at_topk = true;
                    k = nullptr;
                }
        } else if ((end_topk = chain_end_topk(t, &L))) {
            kind = "ffn_moe_topk";
            if (!ask) topk_of[L] = nullptr;
        }
    }
    bool want = kind == "ffn_moe_topk" || (predict_k > 0 && kind == "hc_mixed") ||
                ((q1_thr > 0 || extra_sync) && kind == "ffn_moe_weights_norm");
    if (ask) return want || op_times;
    if (op_times) op_record(t);
    if (end_topk) t = end_topk;
    if (!want || L < 0) return true;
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
        // the 1st record of a layer is the mixer's input, the 2nd the router's: save it for the
        // predictor (P6), which gets it at this layer's top-k, after the real reads are queued;
        // only while generating (one token): in a prompt batch a union of guesses over every
        // token is gigabytes of wasted reads
        hc_x[L].clear();
        if (hc_seen[L]++ % 2 == 0 || L + 1 >= n_layer || t->ne[1] != 1) return true;
        rows(t, hc_x[L]);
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
    auto tf = clk::now();
    if (method == "pread" && layer_ahead > 0 && t->ne[1] > 1 && t->ne[1] >= layer_ahead) {
        read_layer(L, true);
        // not the last layer: a prompt batch computes it for the last token only (top-k experts)
        if (L + 2 < n_layer) read_layer(L + 1, false);
    } else fetch(L, ids, false);
    if (t->ne[1] == 1) t_fetch += secs(tf, clk::now());  // one generated token only
    if (predictor && t->ne[1] == 1) {
        long s = tok_seq.load();
        fetched_pos = s * n_layer + L;
        c_pred_used += predictor->used(L, ids);
        if (!hc_x[L].empty()) predictor->submit(L, s, method, hc_x[L]);
    }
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
        if (i == 0) {  // M1: the model's sizes, not Flash-Next's 512 x 2560
            std::string arch = gguf_get_val_str(g, gguf_find_key(g, "general.architecture"));
            auto u32 = [&](const char * k) {
                int64_t id = gguf_find_key(g, (arch + "." + k).c_str());
                if (id < 0) { fprintf(stderr, "no %s.%s in %s\n", arch.c_str(), k, path.c_str()); exit(1); }
                return (int) gguf_get_val_u32(g, id);
            };
            n_expert = u32("expert_count");
            n_embd = u32("embedding_length");
        }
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
        if (r.second.second != (size_t) n_expert * n_embd * sizeof(float)) { fprintf(stderr, "router of layer %d is not f32 %d x %d\n", L, n_expert, n_embd); exit(1); }
        router.push_back((const float *) (shards[r.first].map + r.second.first));  // no copy: 252 MB stay in the page cache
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

static int selftest() {  // P6 pick(): every range resident, none, limit below k*3
    std::vector<int> by = {7, 3, 5};
    assert(pick(by, 30, [](int, int) { return true; }).empty());
    auto all = pick(by, 30, [](int, int) { return false; });
    assert(all.size() == 9 && all[0] == std::make_pair(7, 0) && all[2] == std::make_pair(7, 2) && all[3] == std::make_pair(3, 0));
    auto lim = pick(by, 4, [](int, int) { return false; });
    assert(lim.size() == 4 && lim.back() == std::make_pair(3, 0));
    auto some = pick(by, 3, [](int e, int p) { return e == 7 || p == 1; });  // 7 resident, up resident
    assert(some.size() == 3 && some[0] == std::make_pair(3, 0) && some[1] == std::make_pair(3, 2) && some[2] == std::make_pair(5, 0));
    // A5 threshold: nothing chosen, everything chosen, exactly at and just under the threshold, off
    assert(!read_whole_layer(0, 512, 0.3f));
    assert(read_whole_layer(512, 512, 0.3f));
    assert(read_whole_layer(256, 512, 0.5f) && !read_whole_layer(255, 512, 0.5f));
    assert(!read_whole_layer(512, 512, 0));
    // G19 chain end: only "ffn_moe_weights_norm-L (reshaped)" of a layer whose topk was seen
    n_layer = 48;
    ggml_tensor k{}, e{};
    topk_of.assign(n_layer, nullptr);
    topk_of[12] = &k;
    int L = -1;
    auto at = [&](const char * name) { snprintf(e.name, sizeof e.name, "%s", name); return chain_end_topk(&e, &L); };
    assert(at("ffn_moe_weights_norm-12 (reshaped)") == &k && L == 12);
    assert(!at("ffn_moe_weights_norm-12") && !at("ffn_moe_weights_norm-12 (reshaped) (view)"));
    assert(!at("ffn_moe_weights_norm-3 (reshaped)") && !at("ffn_moe_weights_norm-48 (reshaped)"));
    assert(!at("ffn_moe_weights_sum-12 (reshaped)"));
    printf("selftest ok\n");
    return 0;
}

static double wired_gb() {  // the whole machine's wired memory (vm_stat "wired down"), Metal buffers included
    vm_statistics64_data_t v;
    mach_msg_type_number_t n = HOST_VM_INFO64_COUNT;
    if (host_statistics64(mach_host_self(), HOST_VM_INFO64, (host_info64_t) &v, &n) != KERN_SUCCESS) return 0;
    return v.wire_count * (double) vm_page_size / 1e9;
}

static std::vector<std::string> read_lines(const std::string & path) {  // prompt files: # comments, \n = newline
    std::vector<std::string> out;
    std::ifstream f(path);
    for (std::string line; std::getline(f, line);) {
        if (line.empty() || line[0] == '#') continue;
        std::string p;
        for (size_t i = 0; i < line.size(); i++) {
            if (line[i] == '\\' && i + 1 < line.size() && line[i + 1] == 'n') { p += '\n'; i++; }
            else p += line[i];
        }
        out.push_back(p);
    }
    return out;
}

int main(int argc, char ** argv) {
    const auto t_start = clk::now();  // A11: load_s = start to the first prompt
    std::string model_path, prompts_path, out_path, range = "1-4", ppl_path, logits_path, step_logits_path, force_path, dialog_path;
    int n_gen = 64, n_threads_io = 8, warmup = 0, n_cthreads = 4, ppl_chunks = 8, moe_cache_mib = 0, n_batch = 4096, n_ubatch = 2048, hint_threads = 0, tpool_poll = -1, gen_ubatch = 0;
    bool pin = false, gpu = false, offload = true, offload_core = false, prefill_ctx = false;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        auto next = [&]() { return std::string(i + 1 < argc ? argv[++i] : ""); };
        if (a == "-m") model_path = next();
        else if (a == "-p") prompts_path = next();
        else if (a == "-o") out_path = next();
        else if (a == "-n") n_gen = std::stoi(next());
        else if (a == "--mode") mode = next();
        else if (a == "--predict") predict_k = std::stoi(next());
        else if (a == "--pred-depth") pred_depth = std::stoi(next());
        else if (a == "--pred-limit") pred_limit = std::stoi(next());
        else if (a == "--hint-threads") hint_threads = std::stoi(next());
        else if (a == "--selftest") return selftest();
        else if (a == "--no-expert-prefetch") setenv("LLAMA_NO_EXPERT_PREFETCH", "1", 1);  // A11, fork: llama-model-loader.cpp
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
        else if (a == "--show") {
            show = fopen(next().c_str(), "w");
            if (!show) { fprintf(stderr, "cannot write %s\n", argv[i]); return 1; }
            setvbuf(show, nullptr, _IONBF, 0);
        }
        else if (a == "--show-split") show_split = true;
        else if (a == "--think") think = true;
        else if (a == "--extra-sync") extra_sync = true;
        else if (a == "--op-times") { op_times_path = next(); op_times = true; }
        else if (a == "--moe-cache") moe_cache_mib = std::stoi(next());
        else if (a == "--logits-out") logits_path = next();
        else if (a == "--step-logits") step_logits_path = next();
        else if (a == "--force") force_path = next();
        else if (a == "--bf16-neon") setenv("GGML_BF16_NEON", "1", 1);  // G9, fork: ggml-cpu/vec.cpp
        else if (a == "--ecores") setenv("GGML_ECORES", next().c_str(), 1);  // G16, fork: ggml-cpu.c E-core helpers
        else if (a == "--ecores-mmid") setenv("GGML_ECORES_MMID", "1", 1);  // G16: helpers on the experts too
        else if (a == "--tpool") tpool_poll = std::stoi(next());
        else if (a == "--batch") n_batch = std::stoi(next());
        else if (a == "--ubatch") n_ubatch = std::stoi(next());
        else if (a == "--layer-read") layer_frac = std::stof(next());
        else if (a == "--no-offload") offload = false;
        else if (a == "--offload-core") offload_core = true;  // G8: GGML_SCHED_OFFLOAD_ACCEL, read when a context makes its scheduler
        else if (a == "--prefill-ctx") prefill_ctx = true;
        else if (a == "--gen-ubatch") gen_ubatch = std::stoi(next());
        else if (a == "--dialog") dialog_path = next();
        else if (a == "--resident-once") resident_once = true;
        else if (a == "--layer-ahead") layer_ahead = std::stoi(next());
        else { fprintf(stderr, "unknown argument %s\n", a.c_str()); return 1; }
    }
    page = (size_t) getpagesize();
    load_layout(model_path);
    auto tp = clk::now();
    double pinned_gb = pin ? pin_core() : 0, pin_s = secs(tp, clk::now());
    if (mode == "pread" || mode == "hybrid") pool = new Pool(n_threads_io, n_layer);
    hc_x.assign(n_layer, {});
    topk_of.assign(n_layer, nullptr);
    cut_at_topk = fixed || q1_thr > 0;
    if (predict_k > 0) predictor = new Predictor();
    if (hint_threads > 0) hinter = new Hinter(hint_threads);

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
    cp.n_ctx = n_batch > 4096 ? n_batch + 256 : 4096;  // B10: --batch 8448 for an 8k prompt needs a context to match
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
    if (mode != "none" || q1_thr > 0 || fixed || op_times) cp.cb_eval = on_tensor;
    // --tpool POLL (B7, G11): the persistent CPU threadpool llama-cli / llama-bench attach (common.cpp);
    // without it ggml creates and joins n-1 threads for every graph split (~49 per token)
    ggml_threadpool * tpool = nullptr;
    auto * cpu_reg = ggml_backend_dev_backend_reg(ggml_backend_dev_by_type(GGML_BACKEND_DEVICE_TYPE_CPU));
    auto * tpool_free = (decltype(ggml_threadpool_free) *) ggml_backend_reg_get_proc_address(cpu_reg, "ggml_threadpool_free");
    if (tpool_poll >= 0) {
        auto * tpool_new = (decltype(ggml_threadpool_new) *) ggml_backend_reg_get_proc_address(cpu_reg, "ggml_threadpool_new");
        ggml_threadpool_params tpp = ggml_threadpool_params_default(n_cthreads);
        tpp.poll = (uint32_t) tpool_poll;
        tpool = tpool_new(&tpp);
        if (!tpool) { fprintf(stderr, "threadpool create failed\n"); return 1; }
    }
    // G8's flag is read when a context makes its scheduler: with --prefill-ctx only the prompt context has it
    auto make_ctx = [&](int ubatch, bool accel) {
        if (accel) setenv("GGML_SCHED_OFFLOAD_ACCEL", "1", 1);
        else unsetenv("GGML_SCHED_OFFLOAD_ACCEL");
        auto p = cp;
        p.n_ubatch = ubatch;
        llama_context * c = llama_init_from_model(model, p);
        if (c && tpool) llama_attach_threadpool(c, tpool, nullptr);
        return c;
    };
    if (!prefill_ctx || gen_ubatch <= 0) gen_ubatch = n_ubatch;
    llama_context * ctx = make_ctx(gen_ubatch, offload_core && !prefill_ctx);
    if (!ctx) { fprintf(stderr, "failed to create the context\n"); return 1; }

    if (!ppl_path.empty()) {
        auto t0 = clk::now();
        double ppl = perplexity(ctx, vocab, ppl_path, ppl_chunks);
        printf("{\"mode\":\"%s\",\"q1\":%.2f,\"gpu\":%d,\"ppl\":%.4f,\"chunks\":%d,\"seconds\":%.1f,\"q1_mean_kept\":%.2f}\n",
               mode.c_str(), q1_thr, (int) gpu, ppl, ppl_chunks, secs(t0, clk::now()),
               c_q1_rows ? (double) c_q1_kept / c_q1_rows : 10.0);
        llama_free(ctx);  // Metal asserts at exit if its buffers are still alive
        if (tpool) tpool_free(tpool);
        llama_model_free(model);
        delete predictor;
        delete hinter;
        delete pool;
        return 0;
    }

    std::vector<std::string> prompts = read_lines(prompts_path), turn2;
    if (!dialog_path.empty()) turn2 = read_lines(dialog_path);
    int lo = std::stoi(range.substr(0, range.find('-'))), hi = std::stoi(range.substr(range.find('-') + 1));
    FILE * tsv = out_path.empty() ? nullptr : fopen(out_path.c_str(), "w");
    // token: the generated id (bit-exact checks), last so the A6-A5 columns keep their places
    if (tsv) fprintf(tsv, "prompt\tphase\tstep\ttokens\tseconds\tdisk_gb\tcpu_s\tpool_gb\twait_s\ttoken\n");
    FILE * lgf = logits_path.empty() ? nullptr : fopen(logits_path.c_str(), "wb");
    FILE * slf = step_logits_path.empty() ? nullptr : fopen(step_logits_path.c_str(), "wb");
    std::map<int, std::vector<llama_token>> forced;  // --force: prompt -> generated ids of a reference .tsv
    if (!force_path.empty()) {
        std::ifstream ff(force_path);
        std::string line;
        std::getline(ff, line);  // header: prompt phase step tokens seconds ... token
        while (std::getline(ff, line)) {
            std::vector<std::string> c;
            std::stringstream ls(line);
            for (std::string x; std::getline(ls, x, '\t');) c.push_back(x);
            if (c.size() >= 10 && c[1] == "1") forced[std::stoi(c[0])].push_back(std::stoi(c[9]));
        }
    }

    auto sp = llama_sampler_chain_default_params();
    llama_sampler * smpl = llama_sampler_chain_init(sp);
    llama_sampler_chain_add(smpl, llama_sampler_init_top_k(20));
    llama_sampler_chain_add(smpl, llama_sampler_init_top_p(think ? 0.95f : 0.8f, 1));
    llama_sampler_chain_add(smpl, llama_sampler_init_temp(think ? 1.0f : 0.7f));
    llama_sampler_chain_add(smpl, llama_sampler_init_dist(42));

    const double load_s = secs(t_start, clk::now());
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
    const int n_vocab = llama_vocab_n_tokens(vocab);
    // G12: time to create / free prompt contexts and to move the state, its size, wired memory peaks
    double g12_create_s = 0, g12_state_s = 0, g12_free_s = 0, state_mb = 0, wired_pp = 0, wired_tg = 0;
    auto save = [](llama_context * c) {  // sequence 0's state: KV, DeltaNet, indexer, token ids (n-gram)
        std::vector<uint8_t> b(llama_state_seq_get_size(c, 0));
        b.resize(llama_state_seq_get_data(c, b.data(), b.size(), 0));
        return b;
    };
    auto load = [](llama_context * c, const std::vector<uint8_t> & b) {
        llama_memory_clear(llama_get_memory(c), true);
        if (llama_state_seq_set_data(c, b.data(), b.size(), 0) != b.size()) { fprintf(stderr, "state restore failed\n"); exit(1); }
    };
    // chat format: Flash-Next's ChatML with an empty think block, or Qwen4's (M1: a system turn
    // "Reasoning effort is set to off|high." and <think></think> without newlines), told apart by the
    // GGUF's own tokenizer.chat_template
    const char * tmpl = llama_model_chat_template(model, nullptr);
    const bool qwen4_chat = tmpl && strstr(tmpl, "Reasoning effort is set to");
    const std::string chat_sys = qwen4_chat ? std::string("<|im_start|>system\nReasoning effort is set to ") + (think ? "high" : "off") + ".<|im_end|>\n" : "";
    const std::string chat_asst = "<|im_start|>assistant\n" + std::string(qwen4_chat ? (think ? "<think>" : "<think></think>")
                                                                                  : (think ? "<think>\n" : "<think>\n\n</think>\n\n"));
    const std::string chat_asst_nothink = "<|im_start|>assistant\n" + std::string(qwen4_chat ? "<think></think>" : "<think>\n\n</think>\n\n");
    auto tokenize = [&](const std::string & text) {
        std::vector<llama_token> tok(text.size() + 16);
        tok.resize(llama_tokenize(vocab, text.c_str(), (int) text.size(), tok.data(), (int) tok.size(), false, true));
        return tok;
    };
    // tok through llama_decode after whatever sequence 0 of ctx holds; tag = the .tsv prompt column.
    // --prefill-ctx: in a fresh prompt context (ctx's state in, the prompt, the state back to ctx), the
    // first token sampled there (*first) and the context freed; the time covers all of it
    auto prefill = [&](int tag, std::vector<llama_token> & tok, bool measured, llama_token * first) {
        const int n = (int) tok.size();
        if (n > n_batch) { fprintf(stderr, "prompt %d: %d tokens > --batch %d\n", tag, n, n_batch); exit(1); }
        std::fill(hc_seen.begin(), hc_seen.end(), 0);
        auto u0 = use();
        auto t0 = clk::now();
        llama_context * pc = nullptr;
        if (prefill_ctx) {
            pc = make_ctx(n_ubatch, offload_core);
            if (!pc) { fprintf(stderr, "failed to create the prompt context\n"); exit(1); }
            g12_create_s += secs(t0, clk::now());
            auto ts = clk::now();
            if (llama_memory_seq_pos_max(llama_get_memory(ctx), 0) >= 0) load(pc, save(ctx));  // D5: a dialog goes on
            g12_state_s += secs(ts, clk::now());
        }
        llama_context * dc = pc ? pc : ctx;
        if (llama_decode(dc, llama_batch_get_one(tok.data(), n)) != 0) { fprintf(stderr, "prompt decode failed\n"); exit(1); }
        wired_pp = std::max(wired_pp, wired_gb());
        // --logits-out: the prompt's last-token logits (what the first generated token is sampled from)
        if (lgf && measured) fwrite(llama_get_logits_ith(dc, -1), sizeof(float), n_vocab, lgf);
        if (pc) {
            auto ts = clk::now();
            auto st = save(pc);
            load(ctx, st);
            g12_state_s += secs(ts, clk::now());
            state_mb = std::max(state_mb, st.size() / 1e6);
            if (slf && measured) fwrite(llama_get_logits_ith(pc, -1), sizeof(float), n_vocab, slf);  // step 0's logits
            *first = llama_sampler_sample(smpl, pc, -1);
            auto tf = clk::now();
            llama_free(pc);
            g12_free_s += secs(tf, clk::now());
        }
        double s = secs(t0, clk::now());
        auto u1 = use();
        Use d{u1.disk_gb - u0.disk_gb, u1.cpu_s - u0.cpu_s, u1.pool_gb - u0.pool_gb, u1.wait_s - u0.wait_s};
        if (measured) {
            pp_s += s; pp_n += n;
            pp_use = {pp_use.disk_gb + d.disk_gb, pp_use.cpu_s + d.cpu_s, pp_use.pool_gb + d.pool_gb, pp_use.wait_s + d.wait_s};
        }
        if (tsv) fprintf(tsv, "%d\t0\t0\t%d\t%.4f\t%.3f\t%.2f\t%.3f\t%.3f\t-1\n", tag, n, s, d.disk_gb, d.cpu_s, d.pool_gb, d.wait_s);
        return s;
    };
    // up to `steps` tokens from the logits the last decode left (step 0 is `first` if the prompt
    // context already sampled it); returns the ids decoded into ctx (an end-of-generation id is not)
    auto generate = [&](int tag, int pi, int steps, bool measured, llama_token first) {
        std::vector<llama_token> ids;
        for (int k = 0; k < steps; k++) {
            const bool given = k == 0 && first != LLAMA_TOKEN_NULL;
            // --step-logits: the logits this step samples from (G9: compare two runs fed the same ids)
            if (slf && measured && !given) fwrite(llama_get_logits_ith(ctx, -1), sizeof(float), n_vocab, slf);
            llama_token id = given ? first : llama_sampler_sample(smpl, ctx, -1);
            if (!force_path.empty()) {  // --force: the reference run's ids, so both runs see the same inputs
                if (k >= (int) forced[pi].size()) break;
                id = forced[pi][k];
            }
            if (show && measured) show_tok(vocab, id);
            if (llama_vocab_is_eog(vocab, id) && !fixed) break;  // --fixed: garbage text, keep the length
            std::fill(hc_seen.begin(), hc_seen.end(), 0);
            tok_seq++;
            auto f0 = faults();
            auto t1 = clk::now();
            op_last = t1; op_active = measured; op_first = true;
            if (llama_decode(ctx, llama_batch_get_one(&id, 1)) != 0) { fprintf(stderr, "decode failed\n"); exit(1); }
            double ds = secs(t1, clk::now());
            if (op_active) { OpStat & o = op_stats["HOST after the last node\t\t\t"]; o.n++; o.s += secs(op_last, clk::now()); }
            op_active = false;
            auto f1 = faults();
            if (measured) {
                tg_s += ds; tg_n++; flt_maj_tg += f1.first - f0.first; flt_min_tg += f1.second - f0.second;
                wired_tg = std::max(wired_tg, wired_gb());
            }
            if (tsv) fprintf(tsv, "%d\t1\t%d\t1\t%.4f\t\t\t\t\t%d\n", tag, k, ds, id);
            ids.push_back(id);
        }
        return ids;
    };
    std::vector<int> order;
    for (int w = 0; w < warmup; w++) order.push_back(-1 - w);  // warmup prompts: from the end of the file
    for (int i = lo; i <= hi && i < (int) prompts.size(); i++) order.push_back(i);
    for (int oi : order) {
        bool measured = oi >= 0;
        int pi = measured ? oi : (int) prompts.size() + oi;
        llama_memory_clear(llama_get_memory(ctx), true);
        auto tok = tokenize(chat_sys + "<|im_start|>user\n" + prompts[pi] + "<|im_end|>\n" + chat_asst);
        if (show && measured) for (llama_token t : tok) show_tok(vocab, t);
        llama_sampler_reset(smpl);
        llama_token first = LLAMA_TOKEN_NULL;
        prefill(pi, tok, measured, &first);
        auto ids = generate(pi, pi, measured ? n_gen : 16, measured, first);
        if (measured && !turn2.empty()) {
            // D5: turn 2 = turn 1's tokens + its answer + the next user turn (the chat template keeps the
            // history as it was: preserve_thinking). The state at the turn boundary stays in RAM.
            if (pi >= (int) turn2.size()) { fprintf(stderr, "--dialog: no second turn for prompt %d\n", pi); return 1; }
            auto ts = clk::now();
            const auto saved = save(ctx);
            const double save_s = secs(ts, clk::now());
            auto suffix = tokenize("<|im_end|>\n<|im_start|>user\n" + turn2[pi] + "<|im_end|>\n" + chat_asst_nothink);
            auto whole = tok;
            whole.insert(whole.end(), ids.begin(), ids.end());
            whole.insert(whole.end(), suffix.begin(), suffix.end());
            // v 1 live: the state just stays; 2 cached: cleared, restored from `saved`; 3 full: cleared,
            // everything recomputed. .tsv tag = 100 * v + prompt; not counted in pp / tg
            auto turn = [&](int v, std::vector<llama_token> & in, std::vector<llama_token> & out) {
                llama_sampler_reset(smpl);
                auto t0 = clk::now();
                if (v == 2) load(ctx, saved);
                if (v == 3) llama_memory_clear(llama_get_memory(ctx), true);
                llama_token f = LLAMA_TOKEN_NULL;
                prefill(100 * v + pi, in, false, &f);
                double ttft = secs(t0, clk::now());
                out = generate(100 * v + pi, pi, n_gen, false, f);
                return ttft;
            };
            std::vector<llama_token> a_live, a_cached, a_full;
            double t_live = turn(1, suffix, a_live), t_cached = turn(2, suffix, a_cached), t_full = turn(3, whole, a_full);
            auto common = [](const std::vector<llama_token> & a, const std::vector<llama_token> & b) {
                size_t i = 0;
                while (i < a.size() && i < b.size() && a[i] == b[i]) i++;
                return i;
            };
            printf("{\"dialog\":%d,\"turn1_tokens\":%zu,\"answer1_tokens\":%zu,\"suffix_tokens\":%zu,\"state_mb\":%.1f,\"save_s\":%.3f,"
                   "\"ttft_live_s\":%.2f,\"ttft_cached_s\":%.2f,\"ttft_full_s\":%.2f,\"gen\":[%zu,%zu,%zu],"
                   "\"cached_eq_live\":%d,\"cached_full_common\":%zu}\n",
                   pi, tok.size(), ids.size(), suffix.size(), saved.size() / 1e6, save_s, t_live, t_cached, t_full,
                   a_live.size(), a_cached.size(), a_full.size(), (int) (a_cached == a_live), common(a_cached, a_full));
            fflush(stdout);
        }
        if (show && measured) fputs("\n\n", show);
        fprintf(stderr, "prompt %d done (%s)\n", pi, measured ? "measured" : "warmup");
    }
    if (tsv) fclose(tsv);
    if (lgf) fclose(lgf);
    if (slf) fclose(slf);
    if (op_times) {  // B7: per token of the measured generation
        FILE * f = fopen(op_times_path.c_str(), "w");
        if (!f) { fprintf(stderr, "cannot write %s\n", op_times_path.c_str()); return 1; }
        fprintf(f, "op\tnode\tweight\ttype\tcalls_per_tok\tms_per_tok\tweight_mb_per_tok\n");
        double n = std::max(1L, tg_n);
        for (auto & [k, o] : op_stats) fprintf(f, "%s\t%.2f\t%.4f\t%.3f\n", k.c_str(), o.n / n, o.s * 1000 / n, o.bytes / 1e6 / n);
        fclose(f);
    }
    double pred_s = 0;  // the predictor's own time, over every generated token (warmup too)
    double gemv_s = 0, pick_s = 0, phint_s = 0;  // the worker may still be on its last job: read under its lock
    if (predictor) { std::lock_guard<std::mutex> l(predictor->m); pred_s = predictor->busy_s; gemv_s = t_gemv; pick_s = t_pick; phint_s = t_hint; }
    double hint_s = 0, hint_first_ms = 0, hint_last_ms = 0;  // A12: threads' time per token, mean delays per layer
    if (hinter) {
        std::lock_guard<std::mutex> l(hinter->m);
        hint_s = hinter->busy_s;
        hint_first_ms = hinter->first_s * 1000 / std::max(1L, hinter->layers);
        hint_last_ms = hinter->last_s * 1000 / std::max(1L, hinter->layers);
    }
    printf("{\"mode\":\"%s\",\"predict\":%d,\"io_threads\":%d,\"pp_tokens\":%ld,\"pp_s\":%.2f,\"pp_tps\":%.3f,"
           "\"tg_tokens\":%ld,\"tg_s\":%.2f,\"tg_tps\":%.3f,\"ranges\":%ld,\"resident\":%ld,\"pred_ranges\":%ld,"
           "\"read_gb\":%.2f,\"wait_s\":%.2f,\"pp_disk_gb\":%.2f,\"pp_cpu_cores\":%.2f,\"pp_pool_gb\":%.2f,\"pp_wait_s\":%.2f,\"batch\":%d,\"ubatch\":%d,\"layer_read\":%.2f,\"offload\":%d,\"offload_core\":%d,\"resident_once\":%d,\"layer_ahead\":%d,\"whole_layers\":%ld,"
           "\"predict_s\":%.2f,\"pred_ms_per_tok\":%.2f,\"pred_resident\":%ld,\"pred_dropped\":%ld,\"pred_late\":%ld,\"pred_experts\":%ld,\"pred_used\":%ld,\"pred_depth\":%d,\"pred_limit\":%d,\"fetch_ms_per_tok\":%.2f,\"load_s\":%.1f,\"hint_threads\":%d,\"hint_ms_per_tok\":%.2f,\"hint_first_ms\":%.3f,\"hint_last_ms\":%.3f,\"gemv_ms\":%.2f,\"pick_ms\":%.2f,\"hint_ms\":%.2f,"
           "\"majflt_per_tok\":%.0f,\"minflt_per_tok\":%.0f,\"pinned_gb\":%.2f,\"pin_s\":%.1f,\"gpu\":%d,\"cthreads\":%d,\"q1\":%.2f,\"q1_mean_kept\":%.2f,"
           "\"by_matrix\":%d,\"fixed\":%d,\"moe_cache_mib\":%d,\"graphs_reused\":%d,\"op_times\":%d,"
           "\"prefill_ctx\":%d,\"gen_ubatch\":%d,\"create_s\":%.2f,\"state_s\":%.3f,\"free_s\":%.3f,\"state_mb\":%.1f,\"wired_pp_gb\":%.2f,\"wired_tg_gb\":%.2f}\n",
           mode.c_str(), predict_k, n_threads_io, pp_n, pp_s, pp_n / pp_s, tg_n, tg_s, tg_n / tg_s, c_ranges.load(),
           c_resident.load(), c_pred_ranges.load(), c_read_bytes.load() / 1e9, t_wait,
           pp_use.disk_gb, pp_use.cpu_s / std::max(1e-9, pp_s), pp_use.pool_gb, pp_use.wait_s, n_batch, n_ubatch, layer_frac, (int) offload, (int) offload_core, (int) resident_once, layer_ahead, c_whole_layers.load(),
           pred_s, pred_s * 1000 / std::max(1L, tok_seq.load()),
           c_pred_resident.load(), c_pred_dropped.load(), c_pred_late.load(), c_pred_experts.load(), c_pred_used.load(), pred_depth, pred_limit,
           t_fetch * 1000 / std::max(1L, tok_seq.load()), load_s, hint_threads, hint_s * 1000 / std::max(1L, tok_seq.load()), hint_first_ms, hint_last_ms,
           gemv_s * 1000 / std::max(1L, tok_seq.load()), pick_s * 1000 / std::max(1L, tok_seq.load()), phint_s * 1000 / std::max(1L, tok_seq.load()),
           (double) flt_maj_tg / std::max(1L, tg_n), (double) flt_min_tg / std::max(1L, tg_n), pinned_gb, pin_s, (int) gpu, n_cthreads, q1_thr,
           c_q1_rows ? (double) c_q1_kept / c_q1_rows : 10.0, (int) by_matrix, (int) fixed, moe_cache_mib,
           llama_perf_context(ctx).n_reused, (int) op_times,
           (int) prefill_ctx, gen_ubatch, g12_create_s, g12_state_s, g12_free_s, state_mb, wired_pp, wired_tg);
    llama_sampler_free(smpl);
    llama_free(ctx);
    if (tpool) tpool_free(tpool);
    llama_model_free(model);
    delete predictor;
    delete hinter;
    delete pool;
    return 0;
}
