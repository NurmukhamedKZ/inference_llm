# stream-20261108-001106

date: 2026-11-08 00:11:06 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 8 1-2 -- hybrid --pin --no-expert-prefetch --ecores 4 hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 hybrid --pin --no-expert-prefetch --ecores 4 hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 hybrid --pin --no-expert-prefetch --ecores 4 hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 9d7fa5fc8 0 local changes)
power: 'Battery Power'
swap: total = 5120.00M  used = 3900.75M  free = 1219.25M  (encrypted)
memory: System-wide memory free percentage: 68%
prompts: data/prefill_prompts.txt 1-2, 8 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4` | **1.93** | 26.90 | 16 | 28717 | 70.7 | 23.6 | 765 | 3901 | 0 | 5.0 | 9.1 | 12.8 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **3.36** | 26.27 | 16 | 25077 | 71.2 | 23.2 | 886 | 4413 | 56928 | 6.9 | 11.3 | 12.9 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4` | **2.75** | 28.87 | 16 | 25165 | 70.2 | 21.6 | 783 | 4214 | 0 | 4.0 | 8.9 | 13.2 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **3.21** | 26.80 | 16 | 24858 | 71.1 | 24.8 | 873 | 4494 | 48702 | 6.2 | 11.4 | 13.6 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4` | **2.89** | 28.19 | 16 | 24534 | 69.9 | 21.8 | 730 | 2866 | 0 | 3.4 | 9.0 | 13.8 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **3.52** | 33.50 | 16 | 24734 | 70.9 | 22.4 | 928 | 2794 | 0 | 3.5 | 10.5 | 13.5 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4` | 1 | 512 | 27.5 | **18.63** | 29.3 | 1.07 | 1.3 | 28.8 | 8.7 (32%) | 62 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4` | 2 | 2048 | 67.7 | **30.25** | 35.4 | 0.52 | 2.5 | 33.7 | 12.2 (18%) | 62 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 512 | 39.5 | **12.96** | 34.6 | 0.88 | 0.5 | 29.1 | 9.0 (23%) | 76 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 2048 | 57.9 | **35.35** | 40.2 | 0.69 | 0.6 | 33.8 | 11.1 (19%) | 76 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4` | 1 | 512 | 26.7 | **19.16** | 29.3 | 1.09 | 1.3 | 28.7 | 8.1 (30%) | 71 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4` | 2 | 2048 | 61.9 | **33.07** | 35.5 | 0.57 | 2.4 | 33.6 | 11.1 (18%) | 71 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 512 | 38.4 | **13.33** | 33.6 | 0.88 | 0.5 | 29.0 | 9.1 (24%) | 76 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 2048 | 57.1 | **35.86** | 38.6 | 0.67 | 0.7 | 33.8 | 12.3 (21%) | 76 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4` | 1 | 512 | 29.6 | **17.27** | 29.2 | 0.98 | 1.4 | 28.7 | 8.9 (30%) | 69 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4` | 2 | 2048 | 61.2 | **33.48** | 34.7 | 0.57 | 2.5 | 33.6 | 11.1 (18%) | 69 |
| 6 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 512 | 26.6 | **19.23** | 29.8 | 1.12 | 0.6 | 28.9 | 8.2 (31%) | 82 |
| 6 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 2048 | 49.8 | **41.14** | 37.2 | 0.75 | 0.7 | 33.8 | 11.2 (23%) | 82 |
