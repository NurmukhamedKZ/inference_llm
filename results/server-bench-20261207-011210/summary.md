# results/server-bench-20261207-011210

| # | mode | runs | tg tok/s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|
| 1 | `-ngl 99 --n-cpu-moe 99 -ub 512` | 1 | - | 6.9 | 1262 | 1352 | yes | 1 |
| 2 | `LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 512` | 1 | 1.39 | 4.9 | -120 | 0 | NO | 0 |
| 3 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 1 | - | 6.5 | 257 | 521 | yes | 1 |
| 4 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 1 | 3.16 | 6.5 | 21 | 131 | NO | 0 |
| 5 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 GGML_ECORES_MMID=1 -ub 2048` | 1 | 2.16 | 6.5 | 23 | 83 | NO | 0 |
| 6 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 512` | 1 | 2.72 | 6.2 | -56 | 0 | NO | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 481% of a core > 30% (clangd 407, WhatsApp 43, cameracaptured 16, cmux 10, coreaudiod 5)
