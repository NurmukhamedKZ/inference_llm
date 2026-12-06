# results/server-bench-20261207-015914

| # | mode | runs | tg tok/s | pp2048 tok/s | TTFT2048 s | pp8186 tok/s | TTFT8186 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_SCHED_OFFLOAD_ACCEL=1 GGML_ECORES=4 -ub 2048` | 3 | 9.15 (7.55-9.37) | 92.2 (87.7-94.4) | 22 (22-23) | 82.3 (81.5-84.7) | 99 (97-100) | 5.4 | 0 (-8-0) | 0 | yes | 0 |
| 2 | `LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 512` | 3 | 4.94 (4.79-5.05) | 14.0 (13.7-14.2) | 146 (144-150) | 13.1 (13.1-13.1) | 624 (624-627) | 3.2 | -16 (-48-0) | 0 | yes | 0 |
