# results/server-bench-20261210-225107

| # | mode | runs | tg tok/s | pp2048 tok/s | TTFT2048 s | pp8186 tok/s | TTFT8186 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 GGML_BF16_NEON=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 4096` | 2 | 9.64 (9.26-10.01) | 102.2 (84.8-119.7) | 21 (17-24) | 110.9 (95.8-126.0) | 75 (65-86) | 6.5 | -60 (-80--40) | 0 | yes | 0 |
| 2 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 GGML_BF16_NEON=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 1024` | 2 | 8.68 (6.63-10.73) | 67.2 (66.5-67.9) | 31 (30-31) | 62.4 (62.3-62.6) | 131 (131-131) | 5.6 | -64 (-88--40) | 0 | yes | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 112% of a core > 30% (cmux 58, spotlightknowled 25, coreaudiod 11, 2.1.341 10, NeptuneOneWallpa 7)
