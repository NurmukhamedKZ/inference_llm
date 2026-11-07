// Gate 3 of task G16: do the 6 E-cores add memory bandwidth to the 4 P-cores on the core's q8_0 GEMVs?
//
// A pass is one token's worth of q8_0 matmuls of --layers DeltaNet layers (real shapes: attn_qkv,
// ssm_out, hc_attn/ffn_up/down, shexp gate/up/down; --shape qkv: attn_qkv only), weights in one
// anonymous buffer (~1 GB at 15 layers: far above the SLC, small enough for no swap), repeated for
// --secs seconds. Each matmul is split exactly as ggml_compute_forward_mul_mat splits a 1-column
// product: chunks of 64 rows taken through an atomic counter (first chunk = thread index), falling
// back to one chunk per thread when there are fewer than 4 chunks per thread; thread 0 resets the
// counter, then a barrier, the rows, a barrier (the node's), like the ggml graph. The kernel is
// ggml's own vec_dot for Q8_0 (input quantized to Q8_0) from the fork's libggml-cpu.
// Threads: --p N with --pqos (ui = QOS_CLASS_USER_INTERACTIVE, default = none) and --e N with
// --eqos (utility, background, default); P threads come first, thread 0 is a P thread.
// Prints one JSON line: GB/s over the first 5 s, steady (from --steady-from s to the end), per 5 s
// bins; per-thread share of rows, GB/s while computing and fraction of chunks on E-cores
// (cpu number from TPIDR_EL0: 0-5 = E, 6-9 = P on M4, see the G16 report); out_hash = bit hash
// of all outputs of the last pass (must not depend on the thread mix: a row is one vec_dot).
//
// Build: clang++ -std=c++17 -O2 pe_bench.cpp -Illama.cpp/ggml/include -Lllama.cpp/build/bin \
//   -lggml-base -lggml-cpu -Wl,-rpath,$PWD/llama.cpp/build/bin -o build/pe_bench
// Usage: ./heavy.sh build/pe_bench [--p 4] [--pqos ui|default] [--e 0] [--eqos utility|background|default]
//          [--secs 60] [--steady-from 20] [--layers 15] [--shape mix|qkv]

#include "ggml.h"
#include "ggml-cpu.h"

#include <pthread.h>
#include <pthread/qos.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <string>
#include <thread>
#include <vector>

using clk = std::chrono::steady_clock;

struct Mat { size_t rows, cols, off, out_off; const void * x; };  // x: quantized input of `cols`

static unsigned cpu_number() { uint64_t p; asm volatile("mrs %0, TPIDR_EL0" : "=r"(p)); return p & 0xfff; }

struct Barrier {  // as ggml_barrier: count up, the last one bumps `passed`, others spin
    std::atomic<int> n{0}, passed{0};
    int nth;
    void wait() {
        int p = passed.load(std::memory_order_relaxed);
        if (n.fetch_add(1, std::memory_order_seq_cst) == nth - 1) { n.store(0, std::memory_order_relaxed); passed.fetch_add(1, std::memory_order_seq_cst); return; }
        while (passed.load(std::memory_order_relaxed) == p) asm volatile("yield");
        std::atomic_thread_fence(std::memory_order_seq_cst);
    }
};

struct Stat { size_t rows = 0, bytes = 0, chunks = 0, chunks_e = 0; double busy = 0; };

static qos_class_t qos(const std::string & s) {
    if (s == "ui") return QOS_CLASS_USER_INTERACTIVE;
    if (s == "utility") return QOS_CLASS_UTILITY;
    if (s == "background") return QOS_CLASS_BACKGROUND;
    if (s == "default") return QOS_CLASS_UNSPECIFIED;
    fprintf(stderr, "bad qos %s\n", s.c_str()); exit(1);
}

int main(int argc, char ** argv) {
    int np = 4, ne = 0, layers = 15;
    double secs = 60, steady_from = 20;
    std::string pq = "ui", eq = "utility", shape = "mix";
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        auto next = [&] { if (i + 1 >= argc) { fprintf(stderr, "%s needs a value\n", a.c_str()); exit(1); } return std::string(argv[++i]); };
        if (a == "--p") np = std::stoi(next());
        else if (a == "--e") ne = std::stoi(next());
        else if (a == "--pqos") pq = next();
        else if (a == "--eqos") eq = next();
        else if (a == "--secs") secs = std::stod(next());
        else if (a == "--steady-from") steady_from = std::stod(next());
        else if (a == "--layers") layers = std::stoi(next());
        else if (a == "--shape") shape = next();
        else { fprintf(stderr, "unknown arg %s\n", a.c_str()); return 1; }
    }
    const int nth = np + ne;
    if (np < 1) { fprintf(stderr, "--p must be >= 1 (thread 0 is a P thread)\n"); return 1; }

    ggml_cpu_init();
    const auto * tt = ggml_get_type_traits_cpu(GGML_TYPE_Q8_0);
    if (tt->vec_dot_type != GGML_TYPE_Q8_0) { fprintf(stderr, "unexpected vec_dot_type\n"); return 1; }
    const size_t blk = 34;  // block_q8_0: fp16 scale + 32 int8, 32 values

    // one DeltaNet layer's q8_0 matmuls as {rows, cols} (GGUF shape is [cols, rows])
    std::vector<std::pair<size_t, size_t>> layer = {{10240, 2560}, {2560, 6144}, {10240, 320}, {320, 10240},
                                                     {10240, 320}, {320, 10240}, {640, 2560}, {640, 2560}, {2560, 640}};
    if (shape == "qkv") layer = {{10240, 2560}};
    else if (shape != "mix") { fprintf(stderr, "bad --shape\n"); return 1; }

    std::vector<Mat> mats;
    size_t wbytes = 0, outs = 0;
    for (int L = 0; L < layers * (shape == "qkv" ? 2 : 1); L++)  // qkv: 2 per layer, ~same bytes as mix
        for (auto [r, c] : layer) { mats.push_back({r, c, wbytes, outs, nullptr}); wbytes += r * (c / 32) * blk; outs += r; }

    // weights: random int8 with a small valid fp16 scale; written, so resident
    std::vector<uint8_t> w(wbytes);
    std::mt19937 rng(1);
    for (size_t i = 0; i < wbytes; i += 4) { uint32_t v = rng(); memcpy(&w[i], &v, std::min<size_t>(4, wbytes - i)); }
    const ggml_fp16_t d = ggml_fp32_to_fp16(0.01f);
    for (size_t i = 0; i < wbytes; i += blk) memcpy(&w[i], &d, 2);

    std::vector<std::vector<uint8_t>> xq;  // one quantized input per distinct cols
    std::vector<size_t> xcols;
    for (auto & m : mats) {
        auto it = std::find(xcols.begin(), xcols.end(), m.cols);
        if (it == xcols.end()) {
            std::vector<float> f(m.cols);
            for (auto & v : f) v = std::uniform_real_distribution<float>(-1, 1)(rng);
            xq.emplace_back(m.cols / 32 * blk);
            tt->from_float(f.data(), xq.back().data(), m.cols);
            xcols.push_back(m.cols);
            it = xcols.end() - 1;
        }
        m.x = xq[it - xcols.begin()].data();
    }
    std::vector<float> out(outs);

    Barrier bar; bar.nth = nth;
    std::atomic<int> chunk{0};
    std::atomic<bool> stop{false};
    std::vector<Stat> st(nth);
    std::vector<double> pass_end;  // seconds since start, written by thread 0
    pass_end.reserve(1 << 20);
    const auto t0 = clk::now();
    auto since = [&](clk::time_point t) { return std::chrono::duration<double>(t - t0).count(); };

    auto work = [&](int ith) {
        if (ith < np) { if (pq != "default") pthread_set_qos_class_self_np(qos(pq), 0); }
        else if (eq != "default") pthread_set_qos_class_self_np(qos(eq), 0);
        Stat & s = st[ith];
        bar.wait();  // everyone has its QoS before the clock matters
        for (;;) {
            for (auto & m : mats) {
                // ggml_compute_forward_mul_mat, nr1 == 1
                int64_t nchunk = (m.rows + 63) / 64;
                if (nchunk < nth * 4) nchunk = nth;
                const int64_t dr = (m.rows + nchunk - 1) / nchunk;
                const size_t rb = (m.cols / 32) * blk;
                if (ith == 0) chunk.store(nth, std::memory_order_relaxed);
                bar.wait();
                for (int64_t c = ith; c < nchunk; c = chunk.fetch_add(1, std::memory_order_relaxed)) {
                    const size_t r0 = dr * c, r1 = std::min<size_t>(r0 + dr, m.rows);
                    const auto ts = clk::now();
                    for (size_t r = r0; r < r1; r++)
                        tt->vec_dot(m.cols, &out[m.out_off + r], 0, w.data() + m.off + r * rb, 0, m.x, 0, 1);
                    s.busy += std::chrono::duration<double>(clk::now() - ts).count();
                    s.rows += r1 - r0; s.bytes += (r1 - r0) * rb; s.chunks++; s.chunks_e += cpu_number() < 6;
                    if (nth >= nchunk) break;
                }
                bar.wait();
            }
            if (ith == 0) { double t = since(clk::now()); pass_end.push_back(t); if (t >= secs) stop.store(true); }
            bar.wait();
            if (stop.load()) break;
        }
    };
    std::vector<std::thread> th;
    for (int i = 0; i < nth; i++) th.emplace_back(work, i);
    for (auto & t : th) t.join();

    // GB/s over [a, b) from pass end times (a pass = wbytes)
    auto gbps = [&](double a, double b) {
        size_t n = 0; double first = -1, last = -1, prev = 0;
        for (double t : pass_end) { if (prev >= a && t <= b) { if (first < 0) first = prev; last = t; n++; } prev = t; }
        return n && last > first ? n * wbytes / (last - first) / 1e9 : 0.0;
    };
    uint64_t h = 1469598103934665603ull;
    for (float v : out) { uint32_t u; memcpy(&u, &v, 4); h = (h ^ u) * 1099511628211ull; }
    size_t rows_all = 0, rows_e = 0;
    for (int i = 0; i < nth; i++) { rows_all += st[i].rows; if (i >= np) rows_e += st[i].rows; }

    printf("{\"p\":%d,\"pqos\":\"%s\",\"e\":%d,\"eqos\":\"%s\",\"shape\":\"%s\",\"mats\":%zu,\"gb\":%.3f,\"secs\":%.1f,\"passes\":%zu,"
           "\"gbps_5s\":%.2f,\"gbps_steady\":%.2f,\"gbps_all\":%.2f,\"e_share\":%.4f,\"bins\":[",
           np, pq.c_str(), ne, eq.c_str(), shape.c_str(), mats.size(), wbytes / 1e9, pass_end.empty() ? 0 : pass_end.back(),
           pass_end.size(), gbps(0, 5), gbps(steady_from, 1e9), gbps(0, 1e9), rows_all ? (double) rows_e / rows_all : 0.0);
    for (double a = 0; a < secs; a += 5) printf("%s%.1f", a > 0 ? "," : "", gbps(a, a + 5));
    printf("],\"threads\":[");
    for (int i = 0; i < nth; i++)
        printf("%s{\"share\":%.4f,\"gbps_busy\":%.2f,\"on_e\":%.3f}", i ? "," : "", rows_all ? (double) st[i].rows / rows_all : 0.0,
               st[i].busy > 0 ? st[i].bytes / st[i].busy / 1e9 : 0.0, st[i].chunks ? (double) st[i].chunks_e / st[i].chunks : 0.0);
    printf("],\"out_hash\":\"%016llx\"}\n", (unsigned long long) h);
}
