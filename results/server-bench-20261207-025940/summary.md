# results/server-bench-20261207-025940

| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 143 | 16.6 | 8.61 | 699 | 8.989 | 5.51 | 0 | 10.1 | yes | 0 |
| 2 | `LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 1` | 143 | 18.2 | 7.86 | 697 | 6.577 | 7.64 | 0 | 3.0 | NO | 0 |
| 3 | `LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 2` | 143 | 18.0 | 7.94 | 697 | 5.432 | 7.63 | 0 | 3.0 | NO | 0 |
| 4 | `LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 3` | 143 | 18.1 | 7.92 | 697 | 4.506 | 7.64 | 0 | 2.0 | NO | 0 |
