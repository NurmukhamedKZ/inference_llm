// Gate 1 of task A13-A14-A15: does the macOS kernel serialize page-cache work per file (vnode)?
//
// Thread A ("compute") walks a list of cold random experts of shard 2 (real layout from the GGUF
// headers) and touches one byte per page of their gate, up and down ranges through mmap: page
// faults, as llama.cpp's expert matmuls take them. Thread B works at the same time on other cold
// ranges, paced like the engine (--b-batch ranges every --b-period-ms):
//   --b hint    fcntl(F_RDADVISE) on them (the engine's hints, A12 / P6)
//   --b touch   touches their pages through mmap (A15 touch threads)
//   --b none    A alone
// --b-file 2: B's ranges are other experts of the same shard 2 as A (variant a, one file);
// --b-file 3: experts of layer 47 in shard 3, --b-file 4: expert-sized ranges of the n-gram table
// in shard 4 (variant b, another file; shard 3 holds only ~1 GB, maybe not enough cold data).
// "Yes" (the queue is per file): A slows down with B in its own file and much less with B in another.
// --b-ranges N: B's fixed amount of work (default 600 ranges = 200 experts, about A's bytes); B
// stops when done, A goes on alone if it is slower. --a-experts 0: B alone (its own call latency).
//
// Cold data: every range is chosen fully outside the page cache (mincore) before the run, A's and
// B's never overlap; the cache is not purged (no sudo), the next run just picks other experts.
// Prints one JSON line: A's time and GB/s, B's ranges, mean / max call latency, bytes.
//
// Build: clang++ -std=c++17 -O2 vnode_bench.cpp -Illama.cpp/ggml/include -Lllama.cpp/build/bin -lggml-base \
//   -Wl,-rpath,$PWD/llama.cpp/build/bin -o build/vnode_bench
// Usage: ./heavy.sh build/vnode_bench -m <first shard> [--b hint|touch|none] [--b-file 2|3|4]
//          [--a-experts 200] [--a-threads 1] [--b-batch 12] [--b-period-ms 4] [--b-ranges 600] [--seed 1]

#include "gguf.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <random>
#include <set>
#include <string>
#include <thread>
#include <vector>

using clk = std::chrono::steady_clock;
static double secs(clk::time_point a, clk::time_point b) { return std::chrono::duration<double>(b - a).count(); }

struct Shard { int fd = -1; char * map = nullptr; size_t size = 0, data = 0; };
struct Range { int shard; size_t off, len; };
using Expert = std::array<Range, 3>;  // gate, up, down

static std::vector<Shard> shards;
static std::vector<std::array<Range, 3>> exps;  // [layer] slice: off of expert 0, len per expert
static size_t page = 16384;
static const int n_expert = 512;

static void load(const std::string & first) {  // as load_layout in stream_bench.cpp
    auto pos = first.find("-00001-of-");
    int n = pos == std::string::npos ? 1 : std::stoi(first.substr(pos + 10, 5));
    std::map<std::string, std::pair<int, std::pair<size_t, size_t>>> where;
    for (int i = 0; i < n; i++) {
        std::string path = first;
        if (n > 1) { char b[8]; snprintf(b, sizeof b, "%05d", i + 1); path.replace(pos + 1, 5, b); }
        gguf_init_params gp = {true, nullptr};
        gguf_context * g = gguf_init_from_file(path.c_str(), gp);
        if (!g) { fprintf(stderr, "cannot read %s\n", path.c_str()); exit(1); }
        Shard s;
        s.data = gguf_get_data_offset(g);
        for (int64_t k = 0; k < gguf_get_n_tensors(g); k++)
            where[gguf_get_tensor_name(g, k)] = {i, {s.data + gguf_get_tensor_offset(g, k), gguf_get_tensor_size(g, k)}};
        gguf_free(g);
        s.fd = open(path.c_str(), O_RDONLY);
        s.size = (size_t) lseek(s.fd, 0, SEEK_END);
        s.map = (char *) mmap(nullptr, s.size, PROT_READ, MAP_SHARED, s.fd, 0);
        shards.push_back(s);
    }
    const char * names[3] = {"ffn_gate_exps", "ffn_up_exps", "ffn_down_exps"};
    for (int L = 0;; L++) {
        std::array<Range, 3> a;
        for (int p = 0; p < 3; p++) {
            auto it = where.find("blk." + std::to_string(L) + "." + names[p] + ".weight");
            if (it == where.end()) return;
            a[p] = {it->second.first, it->second.second.first, it->second.second.second / n_expert};
        }
        exps.push_back(a);
    }
}

static Expert expert(int L, int e) {
    Expert x;
    for (int p = 0; p < 3; p++) x[p] = {exps[L][p].shard, exps[L][p].off + (size_t) e * exps[L][p].len, exps[L][p].len};
    return x;
}

static bool cold(const Range & r) {  // no page of the range in the page cache
    const Shard & s = shards[r.shard];
    size_t a = r.off / page * page, e = (r.off + r.len + page - 1) / page * page;
    std::vector<char> v((e - a) / page);
    if (mincore(s.map + a, e - a, v.data()) != 0) return false;
    for (char c : v) if (c & 1) return false;
    return true;
}

static void touch(const Range & r, std::atomic<long> & sink) {
    const char * m = shards[r.shard].map;
    long s = 0;
    for (size_t o = r.off / page * page; o < r.off + r.len; o += page) s += m[std::max(o, r.off)];
    sink += s;
}

int main(int argc, char ** argv) {
    std::string model, b_mode = "none";
    int b_file = 2, a_experts = 200, a_threads = 1, b_batch = 12, b_total = 600;
    double b_period_ms = 4;
    unsigned seed = (unsigned) clk::now().time_since_epoch().count();
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        auto next = [&]() { return std::string(i + 1 < argc ? argv[++i] : ""); };
        if (a == "-m") model = next();
        else if (a == "--b") b_mode = next();
        else if (a == "--b-file") b_file = std::stoi(next());
        else if (a == "--a-experts") a_experts = std::stoi(next());
        else if (a == "--a-threads") a_threads = std::stoi(next());
        else if (a == "--b-batch") b_batch = std::stoi(next());
        else if (a == "--b-period-ms") b_period_ms = std::stod(next());
        else if (a == "--b-ranges") b_total = std::stoi(next());
        else if (a == "--seed") seed = (unsigned) std::stoul(next());
        else { fprintf(stderr, "unknown argument %s\n", a.c_str()); return 1; }
    }
    if (b_mode != "none" && b_mode != "hint" && b_mode != "touch") { fprintf(stderr, "--b none|hint|touch\n"); return 1; }
    page = (size_t) getpagesize();
    load(model);
    if (exps.size() < 48 || shards.size() < 4) { fprintf(stderr, "expected 48 expert layers in 4 shards\n"); return 1; }
    std::mt19937_64 rng(seed);

    // A: cold experts of the layers in shard 2
    std::vector<int> l2;
    for (int L = 0; L < (int) exps.size(); L++) if (exps[L][0].shard == 1 && exps[L][2].shard == 1) l2.push_back(L);
    std::set<std::pair<int, int>> used;
    auto pick_expert = [&](const std::vector<int> & layers, std::vector<Expert> & out, size_t want) {
        for (long tries = 0; out.size() < want && tries < 200000; tries++) {
            int L = layers[rng() % layers.size()], e = (int) (rng() % n_expert);
            if (used.count({L, e})) continue;
            Expert x = expert(L, e);
            if (!cold(x[0]) || !cold(x[1]) || !cold(x[2])) continue;
            used.insert({L, e});
            out.push_back(x);
        }
    };
    std::vector<Expert> A, B;
    pick_expert(l2, A, a_experts);
    // B: a fixed amount of work, b_total ranges (default ~ A's bytes), the same in every variant
    size_t b_want = b_mode == "none" ? 0 : (size_t) (b_total + 2) / 3;
    if (b_file == 2) pick_expert(l2, B, b_want);
    else if (b_file == 3) pick_expert({47}, B, b_want);
    else if (b_file == 4) {  // expert-sized triples at random 16 KB offsets of the n-gram table
        const Shard & s = shards[3];
        size_t span = exps[0][0].len + exps[0][1].len + exps[0][2].len;
        for (long tries = 0; B.size() < b_want && tries < 200000; tries++) {
            size_t off = (s.data + rng() % (s.size - s.data - span - page)) / page * page;
            Expert x = {Range{3, off, exps[0][0].len}, Range{3, off + exps[0][0].len, exps[0][1].len},
                        Range{3, off + exps[0][0].len + exps[0][1].len, exps[0][2].len}};
            if (!cold(x[0]) || !cold(x[1]) || !cold(x[2])) continue;
            B.push_back(x);
        }
    } else { fprintf(stderr, "--b-file 2|3|4\n"); return 1; }
    if ((int) A.size() < a_experts) { fprintf(stderr, "only %zu cold experts for A\n", A.size()); return 1; }
    std::vector<Range> Br;
    for (auto & x : B) for (auto & r : x) Br.push_back(r);

    std::atomic<long> sink{0};
    long b_ranges = 0, b_bytes = 0, b_batches = 0, b_late = 0;
    double b_call_s = 0, b_call_max = 0, b_s = 0;
    bool b_ran_out = false;
    std::thread tb;
    auto t0 = clk::now();
    if (b_mode != "none") tb = std::thread([&] {
        size_t next = 0;
        auto due = clk::now();
        auto tb0 = clk::now();
        while (next < (size_t) b_total) {
            if (next >= Br.size()) { b_ran_out = true; break; }
            for (int k = 0; k < b_batch && next < Br.size() && next < (size_t) b_total; k++, next++) {
                const Range & r = Br[next];
                auto c0 = clk::now();
                if (b_mode == "hint") {
                    struct radvisory ra = {(off_t) r.off, (int) r.len};
                    fcntl(shards[r.shard].fd, F_RDADVISE, &ra);
                } else touch(r, sink);
                double d = secs(c0, clk::now());
                b_call_s += d; b_call_max = std::max(b_call_max, d);
                b_ranges++; b_bytes += (long) r.len;
            }
            b_batches++;
            due += std::chrono::microseconds((long) (b_period_ms * 1000));
            if (clk::now() > due) { b_late++; due = clk::now(); }  // batch took longer than its period
            else std::this_thread::sleep_until(due);
        }
        b_s = secs(tb0, clk::now());
    });
    auto ta = clk::now();
    long a_bytes = 0;
    if (a_experts > 0) {
        std::vector<std::thread> ts;
        for (int t = 0; t < a_threads; t++) ts.emplace_back([&, t] {
            for (size_t i = t; i < A.size(); i += a_threads) for (auto & r : A[i]) touch(r, sink);
        });
        for (auto & t : ts) t.join();
        for (auto & x : A) for (auto & r : x) a_bytes += (long) r.len;
    }
    double a_s = secs(ta, clk::now());
    if (tb.joinable()) tb.join();
    double total_s = secs(t0, clk::now());
    printf("{\"b\":\"%s\",\"b_file\":%d,\"a_experts\":%d,\"a_threads\":%d,\"a_ms\":%.1f,\"a_gbps\":%.3f,\"a_gb\":%.3f,"
           "\"b_batch\":%d,\"b_period_ms\":%.1f,\"b_ranges\":%ld,\"b_batches\":%ld,\"b_late\":%ld,\"b_gb\":%.3f,"
           "\"b_ms\":%.1f,\"b_call_us\":%.1f,\"b_call_max_us\":%.0f,\"b_ran_out\":%d,\"total_ms\":%.1f,\"seed\":%u,\"sink\":%ld}\n",
           b_mode.c_str(), b_file, a_experts, a_threads, a_s * 1000, a_bytes / 1e9 / std::max(a_s, 1e-9), a_bytes / 1e9,
           b_batch, b_period_ms, b_ranges, b_batches, b_late, b_bytes / 1e9,
           b_s * 1000, b_ranges ? b_call_s * 1e6 / b_ranges : 0, b_call_max * 1e6, (int) b_ran_out, total_s * 1000, seed, sink.load() & 1);
    return 0;
}
