# stream-20261207-035621

date: 2026-12-07 03:56:21 +0500
command: ./bench_stream.sh models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf 96 1-3 -- observe --fixed --no-expert-prefetch --ecores 4 --pin observe --fixed --no-expert-prefetch --ecores 4 --pin --bf16-neon hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --bf16-neon
lock: waited 498 s, held by: pid 92185, since 2026-12-07 03:47:44, zsh ./bench_server.sh models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf 256 1-3 -- LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 1 LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 1 -ngld 0 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 917435371 0 local changes)
power: 'AC Power'
swap: total = 4096.00M  used = 2791.69M  free = 1304.31M  (encrypted)
memory: System-wide memory free percentage: 64%
prompts: data/trace_prompts.txt 1-3, 96 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `observe --fixed --no-expert-prefetch --ecores 4 --pin` | **10.41** | 55.46 | 288 | 2 | 0.0 | 0.0 | 3 | 2792 | 0 | 0.1 | 5.2 | 5.5 | – | 0 |
| 2 | `observe --fixed --no-expert-prefetch --ecores 4 --pin --bf16-neon` | **12.98** | 48.67 | 288 | 1 | 0.0 | 0.0 | 3 | 2792 | 0 | 0.0 | 5.3 | 5.5 | – | 0 |
| 3 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin` | **7.93** | 9.44 | 288 | 4468 | 25.9 | 4.8 | 710 | 2792 | 0 | 1.0 | 7.6 | 10.6 | – | 0 |
| 4 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --bf16-neon` | **9.92** | 9.53 | 288 | 4434 | 25.7 | 4.8 | 972 | 2792 | 0 | 1.0 | 7.6 | 10.6 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `observe --fixed --no-expert-prefetch --ecores 4 --pin` | 1 | 48 | 0.9 | **56.34** | 0.0 | 0.01 | 2.1 | 0.0 | 0.0 (0%) | 13 |
| 1 | `observe --fixed --no-expert-prefetch --ecores 4 --pin` | 2 | 51 | 1.1 | **48.50** | 0.0 | 0.01 | 2.2 | 0.0 | 0.0 (0%) | 13 |
| 1 | `observe --fixed --no-expert-prefetch --ecores 4 --pin` | 3 | 77 | 1.3 | **60.62** | 0.0 | 0.01 | 2.4 | 0.0 | 0.0 (0%) | 13 |
| 2 | `observe --fixed --no-expert-prefetch --ecores 4 --pin --bf16-neon` | 1 | 48 | 1.2 | **39.41** | 0.0 | 0.00 | 2.2 | 0.0 | 0.0 (0%) | 13 |
| 2 | `observe --fixed --no-expert-prefetch --ecores 4 --pin --bf16-neon` | 2 | 51 | 1.1 | **46.25** | 0.0 | 0.00 | 2.2 | 0.0 | 0.0 (0%) | 13 |
| 2 | `observe --fixed --no-expert-prefetch --ecores 4 --pin --bf16-neon` | 3 | 77 | 1.3 | **59.44** | 0.0 | 0.00 | 2.4 | 0.0 | 0.0 (0%) | 13 |
| 3 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin` | 1 | 48 | 5.5 | **8.74** | 6.2 | 1.14 | 0.7 | 6.1 | 1.1 (20%) | 13 |
| 3 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin` | 2 | 51 | 5.9 | **8.63** | 6.3 | 1.06 | 0.6 | 6.1 | 1.0 (16%) | 13 |
| 3 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin` | 3 | 77 | 7.3 | **10.62** | 7.4 | 1.02 | 0.6 | 7.3 | 1.5 (21%) | 13 |
| 4 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --bf16-neon` | 1 | 48 | 5.5 | **8.66** | 6.2 | 1.11 | 0.7 | 6.0 | 1.0 (18%) | 13 |
| 4 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --bf16-neon` | 2 | 51 | 5.8 | **8.73** | 6.3 | 1.08 | 0.6 | 6.2 | 1.2 (20%) | 13 |
| 4 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --bf16-neon` | 3 | 77 | 7.1 | **10.87** | 7.4 | 1.05 | 0.7 | 7.4 | 1.6 (22%) | 13 |
