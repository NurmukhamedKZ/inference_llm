# results/server-bench-20261207-034439

| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 -v` | 31 | 2.0 | 15.29 | 8 | 9.203 | 5.39 | 0 | 2.0 | yes | 0 |
| 2 | `LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 -v --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 1` | 31 | 3.5 | 8.74 | 8 | 8.036 | 7.65 | 0 | 3.0 | yes | 0 |
| 3 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 -v` | 31 | 2.0 | 15.30 | 8 | 12.734 | 5.38 | 0 | 2.0 | yes | 0 |
| 4 | `LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 -v --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 1` | 31 | 3.5 | 8.87 | 8 | 7.982 | 7.55 | 0 | 3.0 | yes | 0 |
