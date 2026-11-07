samples: main 10293, workers 30879 (3.00 thread-eq)

| group | all threads | main | workers |
|---|---|---|---|
| vec_dot q8_0 | 24.6% | 27.0% | 23.8% |
| vec_dot q6_K | 15.8% | 16.3% | 15.7% |
| spin: barriers | 13.9% | 4.4% | 17.1% |
| vec_dot iq2_s | 10.8% | 11.0% | 10.8% |
| vec_dot iq3_xxs | 9.3% | 9.4% | 9.3% |
| vec_dot bf16 | 7.1% | 8.2% | 6.8% |
| vec_dot iq4_nl | 3.2% | 3.3% | 3.2% |
| other ops | 2.9% | 6.6% | 1.7% |
| vec_dot f32 | 2.8% | 3.5% | 2.6% |
| memmove / get_rows | 2.3% | 3.5% | 1.9% |
| mul_mat glue + src1 quantize | 2.1% | 2.5% | 2.0% |
| vec_dot iq2_xxs | 2.0% | 2.0% | 2.0% |
| vec_dot q2_0 | 2.0% | 2.1% | 2.0% |
| idle between graph splits (poll/sleep) | 0.8% | 0.0% | 1.1% |
| vec_dot q5_0 | 0.1% | 0.2% | 0.1% |
| vec_dot f16 | 0.1% | 0.1% | 0.0% |

main extra over workers (ms/token at 116 ms):
- ggml_vec_dot_q8_0_q8_0: 3.8
- ggml_vec_dot_bf16: 1.7
- _platform_memmove: 1.5
- ggml_vec_dot_f32: 1.0
- ???: 0.8
- std::__introsort<std::_ClassicAlgPolicy, cmp_argsort<(ggml_sort_order): 0.7
- ggml_vec_dot_q6_K_q8_K: 0.7
- ggml_compute_forward_dsv4_hc_post: 0.5
- ggml_compute_forward_mul_mat: 0.4
- DYLD-STUB$$vDSP_vmul: 0.3
- ggml_vec_dot_iq2_s_q8_K: 0.3
- expf: 0.3
