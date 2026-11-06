# stream-20261106-225520

date: 2026-11-06 22:55:20 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 4 1-2 -- hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core hybrid --pin --no-expert-prefetch --gpu --ubatch 2048 hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core hybrid --pin --no-expert-prefetch --gpu --ubatch 2048 hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core hybrid --pin --no-expert-prefetch --gpu --ubatch 2048
lock: waited 103 s, held by: pid 26695, since 2026-11-06 22:53:37, zsh results/b7-repack-20261106-224227/run.sh results/b7-repack-20261106-224227
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork bf3550750 0 local changes)
power: 'AC Power'
swap: total = 15360.00M  used = 13644.19M  free = 1715.81M  (encrypted)
memory: System-wide memory free percentage: 58%
prompts: data/prefill_prompts.txt 1-2, 4 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **2.94** | 35.01 | 8 | 29320 | 70.2 | 17.4 | 883 | 3250 | 0 | 1.3 | 8.2 | 14.4 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | **2.86** | 40.75 | 8 | 31307 | 70.4 | 17.8 | 1070 | 3170 | 0 | 1.6 | 10.0 | 13.1 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | **2.44** | 44.20 | 8 | 31736 | 69.9 | 15.6 | 1109 | 3146 | 0 | 1.0 | 9.8 | 13.3 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **2.67** | 33.61 | 8 | 29785 | 69.5 | 16.6 | 832 | 3122 | 0 | 1.4 | 8.2 | 14.5 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | **2.79** | 39.86 | 8 | 31384 | 70.5 | 17.6 | 998 | 3010 | 0 | 2.0 | 10.0 | 12.8 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | **2.40** | 43.88 | 8 | 31921 | 70.0 | 16.4 | 1136 | 2994 | 0 | 1.2 | 9.8 | 13.1 | – | 0 |
| 7 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **2.82** | 33.64 | 8 | 29655 | 69.5 | 16.1 | 817 | 2930 | 0 | 1.2 | 8.1 | 14.3 | – | 0 |
| 8 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | **2.79** | 39.81 | 8 | 31446 | 70.5 | 16.8 | 998 | 2930 | 0 | 1.9 | 9.9 | 12.6 | – | 0 |
| 9 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | **2.35** | 40.03 | 8 | 32271 | 70.0 | 17.3 | 988 | 2922 | 0 | 1.8 | 9.8 | 13.1 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 512 | 25.5 | **20.06** | 29.0 | 1.14 | 1.0 | 28.4 | 6.6 (26%) | 62 |
| 1 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 2048 | 47.6 | **43.02** | 34.6 | 0.73 | 1.5 | 33.6 | 8.4 (18%) | 62 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 1 | 512 | 25.2 | **20.29** | 29.3 | 1.16 | 0.5 | 28.7 | 7.2 (28%) | 80 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 2 | 2048 | 37.6 | **54.48** | 34.7 | 0.92 | 0.5 | 33.6 | 8.7 (23%) | 80 |
| 3 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | 1 | 512 | 21.2 | **24.18** | 29.2 | 1.38 | 0.5 | 28.5 | 6.3 (30%) | 83 |
| 3 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | 2 | 2048 | 36.7 | **55.73** | 34.9 | 0.95 | 0.4 | 33.6 | 7.3 (20%) | 83 |
| 4 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 512 | 25.5 | **20.07** | 29.0 | 1.14 | 1.0 | 28.3 | 6.6 (26%) | 63 |
| 4 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 2048 | 50.7 | **40.42** | 34.7 | 0.69 | 1.5 | 33.5 | 8.5 (17%) | 63 |
| 5 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 1 | 512 | 25.0 | **20.51** | 29.3 | 1.17 | 0.5 | 28.7 | 6.8 (27%) | 78 |
| 5 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 2 | 2048 | 39.3 | **52.17** | 34.7 | 0.88 | 0.5 | 33.7 | 8.6 (22%) | 78 |
| 6 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | 1 | 512 | 21.3 | **24.04** | 29.3 | 1.38 | 0.5 | 28.6 | 6.4 (30%) | 80 |
| 6 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | 2 | 2048 | 37.0 | **55.28** | 34.8 | 0.94 | 0.4 | 33.6 | 7.7 (21%) | 80 |
| 7 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 512 | 25.4 | **20.15** | 29.0 | 1.14 | 1.0 | 28.4 | 6.4 (25%) | 63 |
| 7 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 2048 | 50.7 | **40.41** | 34.8 | 0.69 | 1.5 | 33.5 | 8.0 (16%) | 63 |
| 8 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 1 | 512 | 24.8 | **20.68** | 29.4 | 1.19 | 0.5 | 28.7 | 6.4 (26%) | 79 |
| 8 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 2 | 2048 | 39.5 | **51.79** | 34.8 | 0.88 | 0.5 | 33.7 | 8.4 (21%) | 79 |
| 9 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | 1 | 512 | 21.4 | **23.87** | 29.3 | 1.37 | 0.5 | 28.6 | 6.4 (30%) | 85 |
| 9 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | 2 | 2048 | 42.5 | **48.18** | 34.8 | 0.82 | 0.5 | 33.5 | 8.7 (21%) | 85 |
