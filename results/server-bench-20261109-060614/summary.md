# results/server-bench-20261109-060614

| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 143 | 29.3 | 4.88 | 144 | 4.871 | 7.68 | 0 | 3.0 | yes | 0 |
