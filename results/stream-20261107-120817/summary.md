# stream-20261107-120817

date: 2026-11-07 12:08:17 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 8 1-2 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --offload-core hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512 hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 249 s, held by: pid 12455, since 2026-11-07 12:03:41, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-mmid hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-mmid
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork c68618a25 0 local changes)
power: 'AC Power'
swap: total = 4096.00M  used = 2744.81M  free = 1351.19M  (encrypted)
memory: System-wide memory free percentage: 76%
prompts: data/prefill_prompts.txt 1-2, 8 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **2.93** | 30.54 | 16 | 24471 | 70.2 | 20.5 | 774 | 2745 | 0 | 2.9 | 8.1 | 13.6 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --offload-core` | **2.96** | 40.52 | 16 | 25598 | 70.7 | 19.0 | 1053 | 2729 | 0 | 2.5 | 9.8 | 12.1 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx` | **3.79** | 38.65 | 16 | 24613 | 71.0 | 19.6 | 1025 | 2729 | 0 | 2.2 | 10.6 | 13.8 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | **3.84** | 39.03 | 16 | 24315 | 70.9 | 18.9 | 1040 | 2713 | 0 | 2.1 | 10.3 | 14.1 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch` | **3.25** | 34.22 | 16 | 24207 | 69.5 | 17.4 | 835 | 2689 | 0 | 1.5 | 7.9 | 14.1 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | **3.79** | 38.75 | 16 | 24419 | 70.8 | 18.6 | 1006 | 2689 | 0 | 2.2 | 10.3 | 14.2 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 512 | 26.1 | **19.60** | 29.1 | 1.11 | 1.0 | 28.6 | 7.6 (29%) | 72 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 2048 | 57.7 | **35.49** | 34.9 | 0.60 | 1.6 | 33.7 | 10.6 (18%) | 72 |
| 2 | `hybrid --pin --no-expert-prefetch --offload-core` | 1 | 512 | 24.5 | **20.87** | 29.4 | 1.20 | 0.6 | 28.9 | 7.4 (30%) | 79 |
| 2 | `hybrid --pin --no-expert-prefetch --offload-core` | 2 | 2048 | 38.6 | **53.00** | 34.9 | 0.90 | 0.5 | 33.7 | 8.9 (23%) | 79 |
| 3 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx` | 1 | 512 | 25.4 | **20.17** | 29.6 | 1.16 | 0.6 | 28.9 | 7.4 (29%) | 80 |
| 3 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx` | 2 | 2048 | 40.9 | **50.13** | 35.9 | 0.88 | 0.5 | 33.8 | 9.3 (23%) | 80 |
| 4 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 512 | 25.4 | **20.14** | 29.5 | 1.16 | 0.6 | 28.9 | 7.2 (28%) | 79 |
| 4 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 2048 | 40.2 | **50.99** | 35.4 | 0.88 | 0.5 | 33.8 | 9.2 (23%) | 79 |
| 5 | `hybrid --pin --no-expert-prefetch` | 1 | 512 | 25.3 | **20.24** | 29.0 | 1.15 | 1.0 | 28.5 | 6.7 (26%) | 74 |
| 5 | `hybrid --pin --no-expert-prefetch` | 2 | 2048 | 49.5 | **41.36** | 34.6 | 0.70 | 1.5 | 33.5 | 9.0 (18%) | 74 |
| 6 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 512 | 26.0 | **19.68** | 29.9 | 1.15 | 0.6 | 28.9 | 6.9 (26%) | 80 |
| 6 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 2048 | 40.0 | **51.14** | 34.9 | 0.87 | 0.5 | 33.7 | 9.1 (23%) | 80 |
