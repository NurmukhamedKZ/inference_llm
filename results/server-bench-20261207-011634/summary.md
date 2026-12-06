# results/server-bench-20261207-011634

| # | mode | runs | tg tok/s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|
| 1 | `-ngl 99 --n-cpu-moe 99 -ub 512 -v` | 1 | - | 8.1 | 1105 | 2048 | NO | 1 |
| 2 | `LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 512 -v` | 1 | 1.56 | 4.2 | -200 | 0 | yes | 0 |
| 3 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 -v` | 1 | 2.54 | 6.5 | 44 | 122 | yes | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 126% of a core > 30% (WhatsApp 65, cameracaptured 24, plugin-container 13, com.apple.Driver 12, cmux 12)
