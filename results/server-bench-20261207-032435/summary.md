# results/server-bench-20261207-032435

| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 143 | 16.4 | 8.74 | 699 | 7.726 | 5.45 | -8 | 2.0 | yes | 0 |
| 2 | `LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 1 --spec-draft-p-min 1.01` | 143 | 18.3 | 7.81 | 699 | 5.693 | 7.69 | 0 | 4.0 | yes | 0 |
| 3 | `LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 1 --spec-draft-p-min 0.7` | 143 | 18.4 | 7.76 | 697 | 6.441 | 7.64 | 0 | 3.0 | NO | 0 |
| 4 | `LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 1 --spec-draft-p-min 0.9` | 143 | 18.0 | 7.95 | 697 | 6.492 | 7.62 | 0 | 2.0 | NO | 0 |
| 5 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 143 | 16.5 | 8.68 | 699 | 7.476 | 5.47 | 0 | 2.0 | yes | 0 |
