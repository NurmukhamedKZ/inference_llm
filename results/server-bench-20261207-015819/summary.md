# results/server-bench-20261207-015819

| # | mode | runs | tg tok/s | pp2048 tok/s | TTFT2048 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_SCHED_OFFLOAD_ACCEL=1 GGML_ECORES=4 -ub 2048 -v` | 1 | 7.06 | 84.6 | 24 | 5.3 | -8 | 0 | yes | 0 |
