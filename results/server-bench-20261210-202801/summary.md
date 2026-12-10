# results/server-bench-20261210-202801

| # | mode | runs | tg tok/s | pp2048 tok/s | TTFT2048 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 GGML_BF16_NEON=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 4096` | 1 | 10.66 | 109.0 | 19 | 6.8 | 0 | 0 | yes | 0 |
| 2 | `BMOE=research/repos/bigmoeonedge/src/build/bin/bmoe-server --auto --data-dir research/repos/bigmoeonedge` | 1 | 7.23 | 131.9 | 16 | 6.4 | 0 | 0 | NO | 0 |
| 3 | `BMOE=research/repos/bigmoeonedge/src/build/bin/bmoe-server --auto --data-dir research/repos/bigmoeonedge --device-cache-mb 3276` | 1 | 5.72 | 137.8 | 15 | 8.8 | 0 | 0 | NO | 0 |
