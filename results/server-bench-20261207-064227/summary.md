# results/server-bench-20261207-064227

| # | mode | runs | tg tok/s | pp8186 tok/s | TTFT8186 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 -ub 4096` | 2 | 8.28 (8.14-8.42) | 133.3 (129.0-137.7) | 61 (59-64) | 5.8 | 0 | 0 | yes | 0 |
| 2 | `LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 -b 8192 -ub 8192 -v` | 2 | 8.14 (7.58-8.71) | 141.1 (134.1-148.0) | 58 (55-61) | 6.9 | 0 | 0 | yes | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 130% of a core > 30% (2.1.337 69, spotlightknowled 29, launchd 10, cmux 7, coreduetd 6, corespotlightd 5, IMDPersistenceAg 5)
