// G13: ggml NEON iq2_s / iq3_xxs dot (q8_K activations) vs colibri's NEON path (unpack + gq_dot_i8,
// its own int8 activations per 32), one thread, one expert matrix 640 x 2560, random valid blocks.
#include "ggml.h"
#include "ggml-cpu.h"
#include "ggml_quants.h"
#include <stdio.h>
#include <time.h>
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static unsigned rs = 1; static unsigned rnd(void) { rs = rs * 1103515245u + 12345u; return rs >> 8; }
int main(void) {
    const int K = 2560, N = 640, R = 300;
    enum ggml_type types[2] = {GGML_TYPE_IQ2_S, GGML_TYPE_IQ3_XXS};
    int gq[2] = {GQ_IQ2_S, GQ_IQ3_XXS};
    for (int ti = 0; ti < 2; ti++) {
        enum ggml_type t = types[ti];
        size_t rb = ggml_row_size(t, K), bb = ggml_type_size(t);
        uint8_t * W = malloc(rb * N);
        for (size_t i = 0; i < rb * N; i++) W[i] = rnd() & 0xFF;
        for (size_t b = 0; b < rb * N / bb; b++) { ggml_fp16_t d = ggml_fp32_to_fp16(0.002f + (rnd() % 1000) * 1e-6f); memcpy(W + b * bb, &d, 2); }
        float x[2560]; for (int i = 0; i < K; i++) x[i] = ((int) (rnd() % 20001) - 10000) * 1e-4f;
        // reference: dequantized rows . x in double
        float * deq = malloc(sizeof(float) * K); double ref[640];
        for (int r = 0; r < N; r++) { ggml_get_type_traits(t)->to_float(W + r * rb, deq, K); double s = 0; for (int i = 0; i < K; i++) s += (double) deq[i] * x[i]; ref[r] = s; }
        // ggml
        const struct ggml_type_traits_cpu * tc = ggml_get_type_traits_cpu(t);
        const struct ggml_type_traits_cpu * qc = ggml_get_type_traits_cpu(tc->vec_dot_type);
        uint8_t * xq = malloc(ggml_row_size(tc->vec_dot_type, K)); float yg[640], yc[640];
        double t0 = now();
        for (int rep = 0; rep < R; rep++) { qc->from_float(x, xq, K); for (int r = 0; r < N; r++) tc->vec_dot(K, &yg[r], 0, W + r * rb, 0, xq, 0, 1); }
        double tg = (now() - t0) / R;
        // colibri
        gq_act a = {0}; int8_t * w8 = malloc(K); float sw[2560 / 16], mw[2560 / 16];
        t0 = now();
        for (int rep = 0; rep < R; rep++) {
            gq_act_set(&a, x, 1, K);
            for (int r = 0; r < N; r++) { gq_unpack_row(gq[ti], W + r * rb, K, w8, sw, mw); yc[r] = gq_dot_i8(w8, sw, mw, 0, a.q, a.d, a.s, K); }
        }
        double tcb = (now() - t0) / R;
        double eg = 0, ec = 0, egc = 0, sref = 0;
        for (int r = 0; r < N; r++) {
            sref += fabs(ref[r]);
            eg = fmax(eg, fabs(yg[r] - ref[r])); ec = fmax(ec, fabs(yc[r] - ref[r])); egc = fmax(egc, fabs(yg[r] - yc[r]));
        }
        sref /= N;
        printf("%-8s ggml %.1f us (%.2f GB/s/core), colibri %.1f us (%.2f GB/s/core); max|err| vs double ref (mean |y| %.3g): ggml %.3g colibri %.3g; ggml vs colibri %.3g\n",
               ggml_type_name(t), tg * 1e6, rb * N / tg / 1e9, tcb * 1e6, rb * N / tcb / 1e9, sref, eg, ec, egc);
    }
}
