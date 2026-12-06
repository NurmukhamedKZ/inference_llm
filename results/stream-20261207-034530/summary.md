# stream-20261207-034530

date: 2026-12-07 03:45:30 +0500
command: ./bench_stream.sh models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf 8 0-1 -- hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin observe --fixed --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --ubatch 512 observe --fixed --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --ubatch 512
lock: waited 43 s, held by: pid 86833, since 2026-12-07 03:44:39, zsh ./bench_server.sh models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf 8 3-3 -- LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 -v LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 -v --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 1 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 -v LLAMA_EXPERT_STREAM_HINT_MAX=4 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048 -v --spec-type draft-mtp -md models/Qwen4-35B-A3B-Uncensored/mtp-Qwen4-35B-A3B-Uncensored-Q8_0.gguf --spec-draft-n-max 1
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 917435371 0 local changes)
power: 'AC Power'
swap: total = 4096.00M  used = 2799.69M  free = 1296.31M  (encrypted)
memory: System-wide memory free percentage: 65%
prompts: data/long_prompts.txt 0-1, 8 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin | – | – | – | – | – | – | – | – | – | – | – | – | – | 134 |
| 2 | observe --fixed --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin | – | – | – | – | – | – | – | – | – | – | – | – | – | 134 |
| 3 | hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --ubatch 512 | – | – | – | – | – | – | – | – | – | – | – | – | – | 134 |
| 4 | observe --fixed --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --ubatch 512 | – | – | – | – | – | – | – | – | – | – | – | – | – | 134 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin` | 0 | 2059 | 23.8 | **86.51** | 19.6 | 0.82 | 1.6 | 19.1 | 5.4 (23%) | 74 |
| 2 | `observe --fixed --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin` | 0 | 2059 | 15.2 | **135.79** | 0.2 | 0.02 | 2.9 | 0.0 | 0.0 (0%) | 82 |
| 3 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --ubatch 512` | 0 | 2059 | 51.5 | **39.99** | 55.0 | 1.07 | 1.0 | 54.0 | 11.5 (22%) | 69 |
| 4 | `observe --fixed --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --ubatch 512` | 0 | 2059 | 15.9 | **129.63** | 0.2 | 0.01 | 2.7 | 0.0 | 0.0 (0%) | 67 |
