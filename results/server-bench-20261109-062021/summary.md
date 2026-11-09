# results/server-bench-20261109-062021

| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 77 | 18.0 | 4.28 | 32 | 4.866 | 7.75 | 0 | 8.1 | yes | 0 |
| 2 | `LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 512` | 77 | 53.9 | 1.43 | 32 | 1.901 | 7.24 | 0 | 5.0 | yes | 0 |
