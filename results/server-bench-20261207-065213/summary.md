# results/server-bench-20261207-065213

| # | mode | runs | tg tok/s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|
| 1 | `GGML_BF16_NEON=1 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 3 | 10.83 (10.37-11.50) | 4.9 | 0 | 0 | yes | 0 |
| 2 | `GGML_BF16_NEON=1 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --override-kv qwen4exp.expert_used_count=int:7` | 3 | 11.49 (11.31-12.80) | 4.9 | 0 | 0 | NO | 0 |
| 3 | `GGML_BF16_NEON=1 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --override-kv qwen4exp.expert_used_count=int:6` | 3 | 12.64 (12.24-13.24) | 4.9 | 0 | 0 | NO | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 33% of a core > 30% (corespotlightd 11, spotlightknowled 8, 2.1.337 4, 2.1.337 4, cmux 3, dasd 3)
