# results/server-bench-20261109-035428

| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 2687 | 130.6 | 20.58 | 24 | 0.656 | 8.30 | 0 | 4.0 | yes | 0 |
| 2 | `LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 512` | 2687 | 408.5 | 6.58 | 24 | 1.768 | 3.25 | 0 | 8.0 | yes | 0 |
