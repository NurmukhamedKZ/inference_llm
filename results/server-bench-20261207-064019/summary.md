# results/server-bench-20261207-064019

| # | mode | runs | tg tok/s | pp2048 tok/s | TTFT2048 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 2048` | 2 | 9.35 (9.17-9.52) | 120.3 (120.1-120.5) | 17 (17-17) | 5.1 | 0 | 0 | yes | 0 |
| 2 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 2048` | 1 | 9.39 | 95.6 | 21 | 5.0 | 0 | 0 | yes | 0 |
