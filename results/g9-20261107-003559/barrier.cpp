// G11: per-node cost of a chain of tiny ops (2560 floats) on the ggml CPU backend: barrier + dispatch.
#include "ggml.h"
#include "ggml-cpu.h"
#include <chrono>
#include <cstdio>
int main() {
    for (int ne : {2560, 10240, 2560 * 64}) for (int nth : {1, 4}) {
        const int N = 4000;
        ggml_init_params ip = {(size_t) N * (ne * 4 + 1024) + (64u << 20), nullptr, false};
        ggml_context * ctx = ggml_init(ip);
        ggml_tensor * a = ggml_new_tensor_1d(ctx, GGML_TYPE_F32, ne), * b = ggml_new_tensor_1d(ctx, GGML_TYPE_F32, ne);
        ggml_set_f32(a, 1.0f); ggml_set_f32(b, 1e-6f);
        ggml_tensor * x = a;
        for (int i = 0; i < N; i++) x = ggml_add(ctx, x, b);
        ggml_cgraph * g = ggml_new_graph_custom(ctx, N + 16, false);
        ggml_build_forward_expand(g, x);
        ggml_threadpool_params tpp = ggml_threadpool_params_default(nth);
        ggml_threadpool * tp = ggml_threadpool_new(&tpp);
        ggml_cplan plan = ggml_graph_plan(g, nth, tp);
        std::vector<uint8_t> work(plan.work_size + 1); plan.work_data = work.data();
        ggml_graph_compute(g, &plan);
        auto t0 = std::chrono::steady_clock::now();
        const int R = 20;
        for (int r = 0; r < R; r++) ggml_graph_compute(g, &plan);
        double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        printf("ne %6d threads %d: %.2f us per node\n", ne, nth, s / R / N * 1e6);
        ggml_threadpool_free(tp); ggml_free(ctx);
    }
}
