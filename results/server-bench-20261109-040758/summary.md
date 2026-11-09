# results/server-bench-20261109-040758

| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 512 | 25.8 | 19.84 | 32 | 4.319 | 8.26 | 0 | 4.0 | yes | 0 |
| 2 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 -ub 2048` | 512 | 26.7 | 19.17 | 32 | 4.212 | 8.10 | 0 | 3.0 | yes | 0 |
| 3 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 512` | 512 | 25.9 | 19.78 | 32 | 4.419 | 7.83 | 0 | 3.0 | yes | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 34% of a core > 30% (cmux 16, 2.1.319 6, NeptuneOneWallpa 6, VTDecoderXPCServ 4, coreaudiod 3)
