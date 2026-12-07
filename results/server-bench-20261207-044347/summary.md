# results/server-bench-20261207-044347

| # | mode | runs | tg tok/s | pp2048 tok/s | TTFT2048 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 2048` | 1 | 9.10 | 94.4 | 22 | 5.1 | 0 | 0 | yes | 0 |
| 2 | `LLAMA_EXPERT_AHEAD=1 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 2048` | 1 | 9.21 | 85.4 | 24 | 5.0 | 0 | 0 | yes | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 87% of a core > 30% (2.1.337 60, cmux 16, ServiceExtension 4, lsd 4, Finder 2, coreaudiod 1)
