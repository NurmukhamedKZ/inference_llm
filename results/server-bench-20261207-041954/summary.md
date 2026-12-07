# results/server-bench-20261207-041954

| # | mode | runs | tg tok/s | pp2048 tok/s | TTFT2048 s | pp8186 tok/s | TTFT8186 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 3 | 7.89 (7.70-7.91) | 92.6 (89.2-93.3) | 22 (22-23) | 83.5 (82.8-84.1) | 98 (97-99) | 5.3 | 0 (0-0) | 0 (0-1) | yes | 0 |
| 2 | `GGML_BF16_NEON=1 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 3 | 9.70 (7.43-10.19) | 91.5 (88.6-92.2) | 22 (22-23) | 83.5 (82.9-84.2) | 98 (97-99) | 5.3 | 0 | 0 | NO | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 544% of a core > 30% (clangd 513, cmux 17, spotlightknowled 6, 2.1.337 4, coreaudiod 2, OpenWhispr Helpe 2)
