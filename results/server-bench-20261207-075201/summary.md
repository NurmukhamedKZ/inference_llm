# results/server-bench-20261207-075201

| # | mode | runs | tg tok/s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 -v -ub 2048` | 1 | 8.48 | 4.8 | 0 | 0 | yes | 0 |
| 2 | `LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 -v -ub 4096` | 1 | 6.59 | 5.5 | 0 | 0 | yes | 0 |
| 3 | `LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 -v -b 8192 -ub 8192` | 1 | 7.45 | 6.5 | 0 | 0 | yes | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 51% of a core > 30% (cmux 24, 2.1.337 9, Finder 7, loginwindow 6, opencode 3, PerfPowerService 2)
