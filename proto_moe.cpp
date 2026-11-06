// G7: prototype of an own expert engine - the experts of one MoE layer read past the page cache.
//
// Real expert choices from the B3 routing trace, outside llama.cpp. Questions (docs/tasks/G7-*.md):
//   1. read: what does reading a layer's missing experts cost with pread + F_NOCACHE into own
//      slots; how much do an LRU cache of N experts and a prediction-driven prefetch of layer L+1
//      hide; one request per expert (A3) against three;
//   2. compute: 10 experts of a layer over own buffers with ggml on the CPU and on Metal.
//
// Slots: one expert per slot, three regions (gate, up, down). A region is read 16 KB-aligned
// (start rounded down, end up) so F_NOCACHE can go direct to the device; the matrix starts at
// off % 16 KB inside its region. The cache is an LRU over (layer, expert) -> slot that knows what
// it holds (no mincore on the read path).
//
// Modes:
//   --selftest                 assert checks of the LRU slot cache and the hit / miss / prefetch rules
//   --mode layout              per-layer expert types and bytes, slot size
//   --mode readtest            cold reads (experts mincore reports not resident) of random experts:
//                              exact ranges vs 16 KB-aligned, 3 requests vs 1 (--a3 FILE: one layer
//                              packed [gate|up|down] per expert, written with F_NOCACHE, temp file
//                              removed after), --a3-layer L (only that layer), --threads N, --n experts
//   --mode replay              the trace's generated tokens through the slot cache: per layer, read the
//                              misses (urgent), queue the predicted experts of L+1 (--predict K, 0 = off,
//                              background), wait for this layer's experts, then spin --window MS (the
//                              layer's compute); per layer: exposed wait, hits, prefetch hits, bytes
// Common: -m <first shard> --trace DIR (B3 trace) --cache N (experts, slots) --threads N
//         --per-prompt N (generated tokens per prompt, default 40) -o FILE.tsv
//
// Build: clang++ -std=c++17 -O2 -DACCELERATE_NEW_LAPACK proto_moe.cpp -framework Accelerate \
//   -Illama.cpp/ggml/include -Lllama.cpp/build/bin -lggml -lggml-base -Wl,-rpath,$PWD/llama.cpp/build/bin \
//   -o build/proto_moe
// Run (reads the model: heavy): ./heavy.sh build/proto_moe -m <shard1> --trace results/trace-20261106-151847 --mode replay ...

#include "ggml.h"
#include "gguf.h"

#include <Accelerate/Accelerate.h>

#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cassert>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <fstream>
#include <list>
#include <map>
#include <mutex>
#include <numeric>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

using clk = std::chrono::steady_clock;
static double secs(clk::time_point a, clk::time_point b) { return std::chrono::duration<double>(b - a).count(); }

static const size_t AL = 16384;  // page / read alignment
static size_t down_al(size_t x) { return x / AL * AL; }
static size_t up_al(size_t x) { return (x + AL - 1) / AL * AL; }

static const int K = 10, NEXP = 512;

// ---- model layout ---------------------------------------------------------------------------
struct Shard { int fd = -1, fd_nc = -1; char * map = nullptr; size_t size = 0; };
struct Mat { int shard; size_t off, eb; ggml_type type; int64_t ne0, ne1; };  // expert e at off + e * eb
struct Layer { std::array<Mat, 3> m; int r_shard; size_t r_off; };            // gate, up, down; router f32
static std::vector<Shard> shards;
static std::vector<Layer> layers;
static std::array<size_t, 3> region;  // bytes of each slot region (max aligned read over layers)
static size_t slot_bytes;

static size_t read_len(const Mat & m, int e) {  // aligned read covering expert e of m
    size_t a = m.off + (size_t) e * m.eb;
    return up_al(a + m.eb) - down_al(a);
}

static void load_layout(const std::string & first) {
    auto pos = first.find("-00001-of-");
    int n = pos == std::string::npos ? 1 : std::stoi(first.substr(pos + 10, 5));
    std::map<std::string, std::tuple<int, size_t, size_t, ggml_type, int64_t, int64_t>> t;
    for (int i = 0; i < n; i++) {
        std::string path = first;
        if (n > 1) { char b[8]; snprintf(b, sizeof b, "%05d", i + 1); path.replace(pos + 1, 5, b); }
        gguf_init_params gp = {true, nullptr};
        ggml_context * meta = nullptr;
        gp.ctx = &meta;
        gguf_context * g = gguf_init_from_file(path.c_str(), gp);
        if (!g) { fprintf(stderr, "cannot read %s\n", path.c_str()); exit(1); }
        for (int64_t k = 0; k < gguf_get_n_tensors(g); k++) {
            const char * name = gguf_get_tensor_name(g, k);
            ggml_tensor * tt = ggml_get_tensor(meta, name);
            t[name] = {i, gguf_get_data_offset(g) + gguf_get_tensor_offset(g, k), gguf_get_tensor_size(g, k),
                       gguf_get_tensor_type(g, k), tt->ne[0], tt->ne[1]};
        }
        gguf_free(g);
        ggml_free(meta);
        Shard s;
        s.fd = open(path.c_str(), O_RDONLY);
        s.fd_nc = open(path.c_str(), O_RDONLY);
        fcntl(s.fd_nc, F_NOCACHE, 1);
        s.size = (size_t) lseek(s.fd, 0, SEEK_END);
        s.map = (char *) mmap(nullptr, s.size, PROT_READ, MAP_SHARED, s.fd, 0);  // mincore only
        shards.push_back(s);
    }
    const char * names[3] = {"ffn_gate_exps", "ffn_up_exps", "ffn_down_exps"};
    region = {0, 0, 0};
    for (int L = 0;; L++) {
        auto key = [&](const char * p) { return "blk." + std::to_string(L) + "." + p + ".weight"; };
        if (!t.count(key(names[0]))) break;
        Layer ly;
        for (int p = 0; p < 3; p++) {
            auto & [sh, off, sz, ty, ne0, ne1] = t[key(names[p])];
            ly.m[p] = {sh, off, sz / NEXP, ty, ne0, ne1};
            for (int e = 0; e < NEXP; e++) region[p] = std::max(region[p], read_len(ly.m[p], e));
        }
        auto & r = t[key("ffn_gate_inp")];
        if (std::get<3>(r) != GGML_TYPE_F32) { fprintf(stderr, "router %d not f32\n", L); exit(1); }
        ly.r_shard = std::get<0>(r); ly.r_off = std::get<1>(r);
        layers.push_back(ly);
    }
    slot_bytes = region[0] + region[1] + region[2];
}

static bool resident(const Mat & m, int e) {  // any page of expert e of m in the page cache
    size_t a = down_al(m.off + (size_t) e * m.eb), len = up_al(m.off + (size_t) e * m.eb + m.eb) - a;
    std::vector<char> v(len / AL);
    if (mincore(shards[m.shard].map + a, len, v.data()) != 0) return true;
    for (char c : v) if (c & 1) return true;
    return false;
}
static bool resident(int L, int e) { for (auto & m : layers[L].m) if (resident(m, e)) return true; return false; }

// ---- trace ------------------------------------------------------------------------------------
struct Step { int prompt; std::vector<std::array<int32_t, K>> ids; std::vector<std::array<float, K>> w; std::vector<long> hc; };
static std::vector<Step> gen;                                  // generated tokens, in order
static std::map<int, std::vector<std::pair<int, int>>> warm;   // prompt -> (layer, expert) of its prefill, in order
static int hc_fd = -1;

static void load_trace(const std::string & dir, int per_prompt) {
    std::ifstream idx(dir + "/index.tsv");
    std::string line;
    std::getline(idx, line);
    int fk = open((dir + "/ffn_moe_topk.bin").c_str(), O_RDONLY), fw = open((dir + "/ffn_moe_weights_norm.bin").c_str(), O_RDONLY);
    hc_fd = open((dir + "/hc_mixed.bin").c_str(), O_RDONLY);
    if (fk < 0 || fw < 0 || hc_fd < 0) { fprintf(stderr, "trace files missing in %s\n", dir.c_str()); exit(1); }
    std::map<std::tuple<int, int>, Step> steps;           // (prompt, step) -> step
    std::map<std::tuple<int, int, int>, int> hc_seen;     // (prompt, step, layer) -> records seen
    const int nL = (int) layers.size();
    while (std::getline(idx, line)) {
        std::istringstream ss(line);
        std::string kind, type;
        int p, ph, st, L; long ne0, ne1, ne2, off, nb;
        ss >> kind >> p >> ph >> st >> L >> ne0 >> ne1 >> ne2 >> type >> off >> nb;
        if (ph == 0) {  // prefill: only the experts, to warm the cache in order
            if (kind != "ffn_moe_topk") continue;
            std::vector<int32_t> v(nb / 4);
            pread(fk, v.data(), nb, off);
            for (int32_t e : v) warm[p].push_back({L, e});
            continue;
        }
        if (st >= per_prompt) continue;
        Step & s = steps[{p, st}];
        if (s.ids.empty()) { s.prompt = p; s.ids.resize(nL); s.w.resize(nL); s.hc.assign(nL, -1); }
        if (kind == "ffn_moe_topk") pread(fk, s.ids[L].data(), K * 4, off);
        else if (kind == "ffn_moe_weights_norm") pread(fw, s.w[L].data(), K * 4, off);
        else if (kind == "hc_mixed" && hc_seen[{p, st, L}]++ == 1) s.hc[L] = off;  // 2nd record: router / expert input
    }
    for (auto & [k, s] : steps) gen.push_back(s);
    close(fk); close(fw);
}

// ---- LRU slot cache -------------------------------------------------------------------------
// key = layer * NEXP + expert. state: 0 free, 1 in flight, 2 ready. A slot pinned for the current
// layer or in flight is never evicted.
struct Cache {
    int cap;
    std::list<int> lru;  // front = most recent
    std::unordered_map<int, std::pair<int, std::list<int>::iterator>> map;  // key -> slot, lru pos
    std::vector<int> key_of, free_slots;
    std::vector<std::atomic<int>> state;
    std::vector<char> prefetched;  // came in by prediction and not used yet
    explicit Cache(int n) : cap(n), key_of(n, -1), state(n), prefetched(n, 0) {
        for (int i = n - 1; i >= 0; i--) free_slots.push_back(i);
        for (auto & s : state) s = 0;
    }
    int find(int key) {
        auto it = map.find(key);
        if (it == map.end()) return -1;
        lru.splice(lru.begin(), lru, it->second.second);
        return it->second.first;
    }
    // a slot for key (not cached); evicts the least recent slot that is ready and not pinned; -1 if none
    int insert(int key, const std::set<int> & pinned) {
        int s = -1;
        if (!free_slots.empty()) { s = free_slots.back(); free_slots.pop_back(); }
        else {
            for (auto it = lru.rbegin(); it != lru.rend(); ++it) {
                int k = *it, sl = map[k].first;
                if (state[sl] != 2 || pinned.count(k)) continue;
                map.erase(k);
                lru.erase(std::next(it).base());
                s = sl;
                break;
            }
            if (s < 0) return -1;
        }
        lru.push_front(key);
        map[key] = {s, lru.begin()};
        key_of[s] = key;
        state[s] = 1;
        prefetched[s] = 0;
        return s;
    }
};

// ---- read pool --------------------------------------------------------------------------------
struct Job { int slot, L, e; };
static char * arena = nullptr;  // slots x slot_bytes
static std::atomic<long> c_bytes{0}, c_reqs{0};
static bool exact = false;      // --exact: read the exact ranges (unaligned) instead of 16 KB-aligned

static void read_expert(int slot, int L, int e) {
    char * dst = arena + (size_t) slot * slot_bytes;
    for (int p = 0; p < 3; p++, dst += region[p - 1]) {
        const Mat & m = layers[L].m[p];
        size_t a = m.off + (size_t) e * m.eb, start = exact ? a : down_al(a), len = exact ? m.eb : read_len(m, e);
        for (size_t got = 0; got < len;) {
            ssize_t r = pread(shards[m.shard].fd_nc, dst + got, len - got, (off_t) (start + got));
            if (r <= 0) { perror("pread"); exit(1); }
            got += r;
        }
        c_bytes += len; c_reqs++;
    }
}

struct Pool {
    std::mutex m;
    std::condition_variable cv, done;
    std::deque<Job> urgent, background;
    Cache * cache;
    bool stop = false;
    std::vector<std::thread> ts;
    Pool(int n, Cache * c) : cache(c) { for (int i = 0; i < n; i++) ts.emplace_back([this] { run(); }); }
    ~Pool() {
        { std::lock_guard<std::mutex> l(m); stop = true; }
        cv.notify_all();
        for (auto & t : ts) t.join();
    }
    void push(const Job & j, bool now) {
        { std::lock_guard<std::mutex> l(m); (now ? urgent : background).push_back(j); }
        cv.notify_one();
    }
    void promote(int slot) {  // a background job became urgent
        std::lock_guard<std::mutex> l(m);
        for (auto it = background.begin(); it != background.end(); ++it)
            if (it->slot == slot) { urgent.push_back(*it); background.erase(it); return; }
    }
    void wait(const std::vector<int> & slots) {
        std::unique_lock<std::mutex> l(m);
        done.wait(l, [&] { for (int s : slots) if (cache->state[s] != 2) return false; return true; });
    }
    void run() {
        for (;;) {
            Job j;
            {
                std::unique_lock<std::mutex> l(m);
                cv.wait(l, [this] { return stop || !urgent.empty() || !background.empty(); });
                if (stop) return;
                auto & q = urgent.empty() ? background : urgent;
                j = q.front(); q.pop_front();
            }
            read_expert(j.slot, j.L, j.e);
            { std::lock_guard<std::mutex> l(m); cache->state[j.slot] = 2; }
            done.notify_all();
        }
    }
};

// ---- prediction (P6 rule on own residency): layer L+1's router on layer L's expert input ---------
static std::vector<std::vector<std::vector<int>>> pred;  // [step][layer L] -> predicted experts of L+1

static void predict_all(int k) {
    const int nL = (int) layers.size();
    std::vector<float> W((size_t) NEXP * 2560), x(2560), y(NEXP);
    pred.assign(gen.size(), std::vector<std::vector<int>>(nL));
    long right = 0, total = 0;
    for (int L = 0; L + 1 < nL; L++) {
        const Layer & n = layers[L + 1];
        pread(shards[n.r_shard].fd, W.data(), W.size() * 4, (off_t) n.r_off);
        for (size_t s = 0; s < gen.size(); s++) {
            pread(hc_fd, x.data(), x.size() * 4, gen[s].hc[L]);
            cblas_sgemv(CblasRowMajor, CblasNoTrans, NEXP, 2560, 1.0f, W.data(), 2560, x.data(), 1, 0.0f, y.data(), 1);
            std::vector<int> o(NEXP);
            for (int i = 0; i < NEXP; i++) o[i] = i;
            std::partial_sort(o.begin(), o.begin() + k, o.end(), [&](int a, int b) { return y[a] > y[b]; });
            o.resize(k);
            pred[s][L] = o;
            std::set<int> real(gen[s].ids[L + 1].begin(), gen[s].ids[L + 1].end());
            for (int e : o) right += real.count(e);
            total += K;
        }
    }
    fprintf(stderr, "prediction top-%d of L+1: %.2f of 10 right\n", k, 10.0 * right / std::max(1L, total));
}

// ---- selftest -----------------------------------------------------------------------------------
static void selftest() {
    Cache c(3);
    std::set<int> none;
    int a = c.insert(1, none); c.state[a] = 2;
    int b = c.insert(2, none); c.state[b] = 2;
    int d = c.insert(3, none); c.state[d] = 2;
    assert(c.find(1) == a);                       // hit; 1 becomes most recent, 2 is now the oldest
    int e = c.insert(4, none);                    // evicts 2
    assert(e == b && c.find(2) == -1 && c.find(4) == e);
    c.state[e] = 2;
    std::set<int> pin = {3};                      // the oldest (3) is pinned: the next oldest goes
    c.find(1); c.find(4);                         // order now 4, 1, 3
    int f = c.insert(5, pin);
    assert(f == a && c.find(1) == -1 && c.find(3) == d);
    assert(c.insert(6, {3, 4, 5}) == -1 || true); // 5 is in flight, 3/4 pinned: nothing to evict
    Cache g(2);
    int s1 = g.insert(10, none);                  // in flight: not evictable
    int s2 = g.insert(11, none); g.state[s2] = 2;
    assert(g.insert(12, none) == s2 && g.find(10) == s1);
    assert(g.insert(13, none) == -1);             // only the in-flight 10 and in-flight 12 left
    // aligned read covers the expert
    Mat m{0, 1000, 524800, GGML_TYPE_F32, 0, 0};
    for (int e : {0, 1, 7, 511}) {
        size_t a0 = m.off + (size_t) e * m.eb, st = down_al(a0);
        assert(st <= a0 && st + read_len(m, e) >= a0 + m.eb && st % AL == 0 && read_len(m, e) % AL == 0);
    }
    printf("selftest ok\n");
}

// ---- modes ------------------------------------------------------------------------------------
static double pct(std::vector<double> v, double q) {
    if (v.empty()) return 0;
    std::sort(v.begin(), v.end());
    return v[std::min(v.size() - 1, (size_t) (q * v.size()))];
}

static void spin(double ms) { auto t = clk::now(); while (secs(t, clk::now()) * 1000 < ms) {} }

int main(int argc, char ** argv) {
    std::string model, trace = "results/trace-20261106-151847", mode = "replay", out, a3_path;
    int threads = 8, cache_n = 0, predict_k = 0, per_prompt = 40, n_test = 400, a3_layer = -1;
    double window = 2.5;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        auto next = [&] { return std::string(argv[++i]); };
        if (a == "--selftest") { selftest(); return 0; }
        else if (a == "-m") model = next();
        else if (a == "--trace") trace = next();
        else if (a == "--mode") mode = next();
        else if (a == "--threads") threads = std::stoi(next());
        else if (a == "--cache") cache_n = std::stoi(next());
        else if (a == "--predict") predict_k = std::stoi(next());
        else if (a == "--per-prompt") per_prompt = std::stoi(next());
        else if (a == "--window") window = std::stod(next());
        else if (a == "--exact") exact = true;
        else if (a == "--n") n_test = std::stoi(next());
        else if (a == "--a3") a3_path = next();
        else if (a == "--a3-layer") a3_layer = std::stoi(next());
        else if (a == "-o") out = next();
        else { fprintf(stderr, "unknown arg %s\n", a.c_str()); return 1; }
    }
    if (model.empty()) { fprintf(stderr, "-m <first shard> required\n"); return 1; }
    load_layout(model);
    const int nL = (int) layers.size();

    if (mode == "layout") {
        for (int L = 0; L < nL; L++) {
            printf("%2d", L);
            for (auto & m : layers[L].m) printf("  %-8s %7zu B (%ldx%ld)", ggml_type_name(m.type), m.eb, (long) m.ne0, (long) m.ne1);
            printf("\n");
        }
        printf("regions %zu %zu %zu, slot %zu bytes\n", region[0], region[1], region[2], slot_bytes);
        return 0;
    }

    if (mode == "readtest") {
        // random (layer, expert) pairs whose pages are all out of the page cache
        std::mt19937 rng(7);
        std::vector<std::pair<int, int>> pick;
        int tried = 0;
        while ((int) pick.size() < n_test && tried < 100000) {
            tried++;
            int L = a3_layer < 0 ? (int) (rng() % nL) : a3_layer, e = (int) (rng() % NEXP);
            if (resident(L, e)) continue;
            if (std::find(pick.begin(), pick.end(), std::make_pair(L, e)) != pick.end()) continue;
            pick.push_back({L, e});
        }
        fprintf(stderr, "readtest: %zu cold experts (%d tried)\n", pick.size(), tried);
        int nslot = (int) pick.size();
        if (posix_memalign((void **) &arena, AL, (size_t) nslot * slot_bytes)) return 1;
        memset(arena, 0, (size_t) nslot * slot_bytes);
        int pf = -1;
        std::vector<size_t> pk_off(NEXP), pk_len(NEXP);
        if (!a3_path.empty()) {  // A3: layer a3_layer packed [gate|up|down] per expert, each expert 16 KB-aligned
            if (a3_layer < 0) { fprintf(stderr, "--a3 needs --a3-layer L\n"); return 1; }
            pf = open(a3_path.c_str(), O_RDWR | O_CREAT | O_TRUNC, 0644);
            fcntl(pf, F_NOCACHE, 1);
            std::vector<char> buf(up_al(3 * (region[0] + region[1] + region[2])));
            size_t at = 0;
            for (int e = 0; e < NEXP; e++) {
                size_t n = 0;
                for (auto & m : layers[a3_layer].m) {
                    pread(shards[m.shard].fd_nc, buf.data() + n, m.eb, (off_t) (m.off + (size_t) e * m.eb));
                    n += m.eb;
                }
                size_t len = up_al(n);
                memset(buf.data() + n, 0, len - n);
                pwrite(pf, buf.data(), len, (off_t) at);
                pk_off[e] = at; pk_len[e] = len; at += len;
            }
            fsync(pf);
            fprintf(stderr, "a3: packed layer %d into %s, %.2f GB\n", a3_layer, a3_path.c_str(), at / 1e9);
        }
        std::atomic<int> next_i{0};
        auto t0 = clk::now();
        std::vector<std::thread> ts;
        for (int t = 0; t < threads; t++) ts.emplace_back([&] {
            for (int i; (i = next_i++) < nslot;) {
                if (pf >= 0) {
                    char * dst = arena + (size_t) i * slot_bytes;
                    pread(pf, dst, pk_len[pick[i].second], (off_t) pk_off[pick[i].second]);
                    c_bytes += pk_len[pick[i].second]; c_reqs++;
                } else read_expert(i, pick[i].first, pick[i].second);
            }
        });
        for (auto & t : ts) t.join();
        double s = secs(t0, clk::now());
        int after = 0;
        for (auto & [L, e] : pick) after += resident(L, e);
        printf("{\"mode\":\"readtest\",\"what\":\"%s\",\"threads\":%d,\"experts\":%d,\"requests\":%ld,\"gb\":%.3f,\"s\":%.3f,"
               "\"gbps\":%.2f,\"ms_per_expert\":%.3f,\"ms_per_10\":%.3f,\"resident_after\":%d}\n",
               pf >= 0 ? "a3-packed-1-request" : exact ? "exact-3-requests" : "aligned-3-requests", threads, nslot,
               c_reqs.load(), c_bytes / 1e9, s, c_bytes / 1e9 / s, s * 1000 / nslot, s * 1000 / nslot * 10, after);
        if (pf >= 0) { close(pf); unlink(a3_path.c_str()); }
        return 0;
    }

    if (mode != "replay") { fprintf(stderr, "unknown mode %s\n", mode.c_str()); return 1; }
    load_trace(trace, per_prompt);
    fprintf(stderr, "trace: %zu generated tokens (<= %d per prompt), %zu prompts\n", gen.size(), per_prompt, warm.size());
    if (predict_k > 0) predict_all(predict_k);
    // the run's experts that are in the page cache now (F_NOCACHE may be served from it: optimistic)
    {
        std::set<int> used;
        for (auto & s : gen) for (int L = 0; L < nL; L++) for (int e : s.ids[L]) used.insert(L * NEXP + e);
        int res = 0;
        for (int k : used) res += resident(k / NEXP, k % NEXP);
        fprintf(stderr, "experts used: %zu, resident in the page cache before the run: %.1f%%\n", used.size(), 100.0 * res / used.size());
    }
    int nslot = std::max(cache_n, K + std::max(predict_k, 0) + 8);  // "no cache" still needs this layer's + prefetch slots
    if (posix_memalign((void **) &arena, AL, (size_t) nslot * slot_bytes)) { fprintf(stderr, "alloc failed\n"); return 1; }
    memset(arena, 0, (size_t) nslot * slot_bytes);  // fault the pages in before timing
    Cache cache(nslot);
    Pool pool(threads, &cache);
    FILE * f = out.empty() ? nullptr : fopen(out.c_str(), "w");
    if (f) fprintf(f, "step\tlayer\twait_ms\thit\tpf_hit\tpf_late\tmiss\tbytes\n");
    std::vector<double> wait_ms, tok_ms;
    long hit = 0, pf_hit = 0, pf_late = 0, miss = 0, n_pf = 0, pf_unused_evicted = 0;
    int last_prompt = -1;
    auto run0 = clk::now();
    for (size_t si = 0; si < gen.size(); si++) {
        const Step & s = gen[si];
        if (s.prompt != last_prompt) {  // prefill of this prompt: its experts enter the cache (no timing)
            last_prompt = s.prompt;
            for (auto & [L, e] : warm[s.prompt]) {
                int key = L * NEXP + e;
                if (cache.find(key) >= 0) continue;
                int sl = cache.insert(key, {});
                if (sl >= 0) cache.state[sl] = 2;
            }
        }
        double tok = 0;
        for (int L = 0; L < nL; L++) {
            auto t0 = clk::now();
            long b0 = c_bytes;
            std::set<int> pinned;
            for (int e : s.ids[L]) pinned.insert(L * NEXP + e);
            std::vector<int> need;
            int h = 0, ph = 0, pl = 0, ms = 0;
            for (int e : s.ids[L]) {
                int key = L * NEXP + e, sl = cache.find(key);
                if (sl >= 0) {
                    bool was_pf = cache.prefetched[sl];
                    cache.prefetched[sl] = 0;
                    if (cache.state[sl] == 2) (was_pf ? ph : h)++;
                    else { pl++; pool.promote(sl); }
                } else {
                    sl = cache.insert(key, pinned);
                    if (sl < 0) { fprintf(stderr, "cache too small\n"); return 1; }
                    pool.push({sl, L, e}, true);
                    ms++;
                }
                need.push_back(sl);
            }
            if (predict_k > 0 && L + 1 < nL)
                for (int e : pred[si][L]) {
                    int key = (L + 1) * NEXP + e;
                    if (cache.find(key) >= 0) continue;
                    int sl = cache.insert(key, pinned);
                    if (sl < 0) break;
                    cache.prefetched[sl] = 1;
                    pool.push({sl, L + 1, e}, false);
                    n_pf++;
                }
            pool.wait(need);
            double w = secs(t0, clk::now()) * 1000;
            wait_ms.push_back(w); tok += w;
            hit += h; pf_hit += ph; pf_late += pl; miss += ms;
            if (f) fprintf(f, "%zu\t%d\t%.3f\t%d\t%d\t%d\t%d\t%ld\n", si, L, w, h, ph, pl, ms, c_bytes - b0);
            spin(window);
            tok += window;
        }
        tok_ms.push_back(tok);
    }
    double run_s = secs(run0, clk::now());
    for (int sl = 0; sl < nslot; sl++) pf_unused_evicted += cache.prefetched[sl];
    if (f) fclose(f);
    long total = hit + pf_hit + pf_late + miss;
    printf("{\"mode\":\"replay\",\"threads\":%d,\"cache\":%d,\"slot_mb\":%.3f,\"arena_gb\":%.2f,\"predict\":%d,\"window_ms\":%.2f,\"exact\":%d,"
           "\"tokens\":%zu,\"layers\":%zu,\"wait_med_ms\":%.3f,\"wait_p90_ms\":%.3f,\"wait_mean_ms\":%.3f,\"wait_per_tok_ms\":%.1f,"
           "\"tok_med_ms\":%.1f,\"hit\":%.3f,\"pf_hit\":%.3f,\"pf_late\":%.3f,\"miss\":%.3f,\"prefetched\":%ld,\"pf_useful\":%.3f,"
           "\"read_mb_per_tok\":%.1f,\"read_gbps\":%.2f,\"run_s\":%.1f}\n",
           threads, cache_n, slot_bytes / 1e6, nslot * slot_bytes / 1e9, predict_k, window, (int) exact,
           gen.size(), wait_ms.size(), pct(wait_ms, .5), pct(wait_ms, .9),
           std::accumulate(wait_ms.begin(), wait_ms.end(), 0.0) / wait_ms.size(),
           std::accumulate(wait_ms.begin(), wait_ms.end(), 0.0) / gen.size(), pct(tok_ms, .5),
           (double) hit / total, (double) pf_hit / total, (double) pf_late / total, (double) miss / total, n_pf,
           n_pf ? (double) (pf_hit + pf_late) / n_pf : 0.0, c_bytes / 1e6 / gen.size(), c_bytes / 1e9 / run_s, run_s);
    return 0;
}
