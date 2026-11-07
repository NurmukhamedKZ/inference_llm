// G9 check: ggml CPU mul_mat with bf16 weights vs a double reference (same bf16-rounded inputs).
#include "ggml.h"
#include "ggml-cpu.h"
#include <cmath>
#include <cstdio>
#include <random>
#include <chrono>
int main() {
    const int K = 2560, N = 512, REP = 2000;
    ggml_init_params ip = {256u << 20, nullptr, false};
    ggml_context * ctx = ggml_init(ip);
    ggml_tensor * w = ggml_new_tensor_2d(ctx, GGML_TYPE_BF16, K, N);
    ggml_tensor * x = ggml_new_tensor_1d(ctx, GGML_TYPE_F32, K);
    std::mt19937 rng(1); std::normal_distribution<float> nd(0, 1);
    for (int i = 0; i < K * N; i++) ((ggml_bf16_t *) w->data)[i] = ggml_fp32_to_bf16(nd(rng) * 0.05f);
    for (int i = 0; i < K; i++) ((float *) x->data)[i] = nd(rng);
    ggml_tensor * y = ggml_mul_mat(ctx, w, x);
    ggml_cgraph * g = ggml_new_graph(ctx);
    ggml_build_forward_expand(g, y);
    ggml_graph_compute_with_ctx(ctx, g, 4);
    double maxrel = 0, maxabs = 0;
    for (int r = 0; r < N; r++) {
        double ref = 0;
        for (int k = 0; k < K; k++)  // activations are rounded to bf16 by ggml (vec_dot_type = BF16)
            ref += (double) ggml_bf16_to_fp32(((ggml_bf16_t *) w->data)[r * K + k]) * ggml_bf16_to_fp32(ggml_fp32_to_bf16(((float *) x->data)[k]));
        double d = std::fabs(((float *) y->data)[r] - ref);
        maxabs = std::max(maxabs, d); maxrel = std::max(maxrel, d / (std::fabs(ref) + 1e-6));
    }
    auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < REP; i++) ggml_graph_compute_with_ctx(ctx, g, 4);
    double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    printf("max |diff| %.3g, max rel %.3g; %.1f us per mul_mat, %.1f GB/s (weights in L2/SLC: speed only indicative)\n",
           maxabs, maxrel, s / REP * 1e6, (double) K * N * 2 * REP / s / 1e9);
}
