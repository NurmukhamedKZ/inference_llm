# stream-20261109-025948

date: 2026-11-09 02:59:48 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 8 1-2 -- hybrid --pin --no-expert-prefetch --ecores 4 hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 hybrid --pin --no-expert-prefetch --ecores 4 hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 hybrid --pin --no-expert-prefetch --ecores 4 hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 9d7fa5fc8 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1401.81M  free = 1670.19M  (encrypted)
memory: System-wide memory free percentage: 76%
prompts: data/prefill_prompts.txt 1-2, 8 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4` | **3.34** | 33.45 | 16 | 23688 | 69.7 | 15.4 | 824 | 1402 | 0 | 1.3 | 7.9 | 14.7 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **3.81** | 40.27 | 16 | 24165 | 70.7 | 16.7 | 1041 | 1402 | 0 | 1.5 | 10.4 | 14.6 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4` | **3.19** | 32.43 | 16 | 24094 | 69.3 | 15.0 | 812 | 1402 | 0 | 1.3 | 8.3 | 14.6 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **3.59** | 38.98 | 16 | 24370 | 70.7 | 16.4 | 1031 | 1386 | 0 | 1.4 | 10.6 | 14.3 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4` | **3.23** | 32.54 | 16 | 23955 | 69.3 | 14.2 | 784 | 1386 | 0 | 0.9 | 8.1 | 14.3 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **3.64** | 37.93 | 16 | 24357 | 70.7 | 16.7 | 1000 | 1386 | 0 | 1.7 | 10.6 | 14.4 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4` | 1 | 512 | 25.9 | **19.75** | 29.1 | 1.12 | 1.3 | 28.4 | 6.4 (25%) | 73 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4` | 2 | 2048 | 50.6 | **40.46** | 34.7 | 0.68 | 2.4 | 33.4 | 7.2 (14%) | 73 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 512 | 24.9 | **20.53** | 29.4 | 1.18 | 0.6 | 28.8 | 6.8 (27%) | 80 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 2048 | 38.6 | **53.02** | 35.0 | 0.91 | 0.7 | 33.7 | 8.0 (21%) | 80 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4` | 1 | 512 | 25.7 | **19.95** | 29.0 | 1.13 | 1.3 | 28.4 | 6.4 (25%) | 64 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4` | 2 | 2048 | 53.3 | **38.43** | 34.8 | 0.65 | 2.5 | 33.4 | 7.2 (14%) | 64 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 512 | 25.2 | **20.34** | 29.4 | 1.17 | 0.6 | 28.8 | 5.9 (24%) | 78 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 2048 | 40.5 | **50.58** | 35.4 | 0.88 | 0.7 | 33.7 | 8.2 (20%) | 78 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4` | 1 | 512 | 25.1 | **20.42** | 29.0 | 1.16 | 1.3 | 28.4 | 5.7 (23%) | 60 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4` | 2 | 2048 | 53.6 | **38.22** | 34.7 | 0.65 | 2.5 | 33.3 | 7.0 (13%) | 60 |
| 6 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 512 | 25.5 | **20.12** | 29.4 | 1.16 | 0.6 | 28.9 | 6.4 (25%) | 77 |
| 6 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 2048 | 42.0 | **48.72** | 35.9 | 0.85 | 0.7 | 33.7 | 8.0 (19%) | 77 |
