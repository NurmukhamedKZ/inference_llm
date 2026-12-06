# results/server-bench-20261207-035928

| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 2036 | 24.5 | 83.23 | 8 | 6.167 | 5.52 | 0 | 2.0 | yes | 0 |
| 2 | `LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 1` | 2036 | 27.6 | 73.70 | 8 | 6.646 | 7.68 | 0 | 3.0 | yes | 0 |
| 3 | `LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 1 -ngld 0` | 2036 | 28.2 | 72.11 | 8 | 5.132 | 6.33 | 0 | 3.0 | yes | 0 |
