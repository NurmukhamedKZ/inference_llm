21682 compute threads seen (main + short-lived workers), 63069 samples of 4 threads x 1 ms
| kernel group | share of thread time |
|---|---|
| vec_dot q8_0 | 26.0% |
| vec_dot q6_K | 15.4% |
| spin: barriers / waiting | 15.1% |
| vec_dot iq2_s | 9.8% |
| vec_dot iq3_xxs | 7.9% |
| vec_dot bf16 | 7.4% |
| vec_dot f32 | 3.4% |
| vec_dot iq4_nl | 3.2% |
| other ops | 2.7% |
| mul_mat glue + src1 quantize | 2.3% |
| memmove / get_rows (state copies) | 2.0% |
| vec_dot iq2_xxs | 2.0% |
| vec_dot q2_0 | 1.9% |
| thread create/join | 0.6% |
| vec_dot q5_0 | 0.1% |
| vec_dot f16 | 0.1% |

inclusive, main thread + workers:
- ggml_threadpool_new_impl: 0.24% of thread time
- ggml_threadpool_free: 0.13% of thread time
- llama_sampler_sample: 0.02% of thread time
- on_tensor: 0.13% of thread time
- ggml_backend_sched_alloc_graph: 0.00% of thread time
- build_graph: 0.00% of thread time
- set_inputs: 0.00% of thread time
