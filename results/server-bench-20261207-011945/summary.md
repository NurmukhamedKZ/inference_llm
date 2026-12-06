# results/server-bench-20261207-011945

| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 143 | 23.1 | 6.19 | 699 | 2.668 | 7.17 | -1431 | 3.0 | yes | 0 |
| 2 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 1` | 143 | 24.8 | 5.76 | 697 | 2.342 | 9.27 | 578 | 5.0 | NO | 0 |
| 3 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 2` | 143 | 28.8 | 4.96 | 697 | 2.305 | 9.30 | -2838 | 3.0 | NO | 0 |
| 4 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 3` | 143 | 18.2 | 7.84 | 697 | 3.363 | 7.64 | -72 | 3.0 | NO | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 138% of a core > 30% (WhatsApp 64, OpenWhispr Helpe 22, cameracaptured 20, cmux 15, OpenWhispr Helpe 11, plugin-container 8)
