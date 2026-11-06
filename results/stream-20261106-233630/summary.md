# stream-20261106-233630

date: 2026-11-06 23:36:30 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 4 1-2 -- hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core hybrid --pin --no-expert-prefetch --gpu --ubatch 2048 hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core --layer-ahead 256 hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core hybrid --pin --no-expert-prefetch --gpu --ubatch 2048 hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core --layer-ahead 256 hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core hybrid --pin --no-expert-prefetch --gpu --ubatch 2048 hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core --layer-ahead 256
lock: waited 142 s, held by: pid 70625, since 2026-11-06 23:34:07, zsh results/b7-clean-20261106-231923/run.sh results/b7-clean-20261106-231923
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork bf3550750 0 local changes)
power: 'AC Power'
swap: total = 4096.00M  used = 2521.75M  free = 1574.25M  (encrypted)
memory: System-wide memory free percentage: 78%
prompts: data/prefill_prompts.txt 1-2, 4 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 54% of a core > 30% (cmux 18, 2.1.319 12, sysmond 6, Finder 6, caveman-proxy 6, 2.1.319 5)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **2.74** | 32.46 | 8 | 30288 | 70.2 | 18.4 | 810 | 2522 | 0 | 1.8 | 8.1 | 14.0 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | **2.67** | 39.50 | 8 | 31809 | 70.6 | 17.4 | 1013 | 2514 | 0 | 2.0 | 9.8 | 12.3 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | **2.65** | 43.26 | 8 | 32211 | 70.3 | 16.4 | 1091 | 2514 | 0 | 1.2 | 9.5 | 12.7 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core --layer-ahead 256` | **2.35** | 37.75 | 8 | 32052 | 100.2 | 3.0 | 1204 | 2514 | 0 | 1.7 | 10.1 | 12.3 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **2.80** | 33.23 | 8 | 29792 | 69.8 | 17.3 | 765 | 2514 | 0 | 1.4 | 7.9 | 14.1 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | **2.81** | 41.12 | 8 | 31639 | 70.6 | 17.6 | 1070 | 2514 | 0 | 1.7 | 9.7 | 12.6 | – | 0 |
| 7 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | **2.61** | 43.97 | 8 | 32084 | 70.2 | 17.1 | 1135 | 2514 | 0 | 1.0 | 9.5 | 13.0 | – | 0 |
| 8 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core --layer-ahead 256` | **2.60** | 41.79 | 8 | 31938 | 99.9 | 3.3 | 1309 | 2514 | 0 | 1.4 | 9.8 | 12.5 | – | 0 |
| 9 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **2.71** | 32.53 | 8 | 29963 | 69.5 | 17.0 | 804 | 2514 | 0 | 1.6 | 7.9 | 14.1 | – | 0 |
| 10 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | **2.76** | 39.24 | 8 | 31716 | 70.5 | 17.5 | 1002 | 2514 | 0 | 2.2 | 9.7 | 12.7 | – | 0 |
| 11 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | **2.44** | 42.89 | 8 | 32287 | 70.2 | 16.4 | 1090 | 2514 | 0 | 1.5 | 9.7 | 12.8 | – | 0 |
| 12 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core --layer-ahead 256` | **2.50** | 37.05 | 8 | 32280 | 100.8 | 2.7 | 1261 | 2490 | 0 | 1.8 | 10.1 | 12.3 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 512 | 25.9 | **19.81** | 29.2 | 1.13 | 1.0 | 28.5 | 6.9 (27%) | 74 |
| 1 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 2048 | 53.0 | **38.63** | 34.8 | 0.66 | 1.6 | 33.5 | 9.3 (17%) | 74 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 1 | 512 | 24.5 | **20.89** | 29.4 | 1.20 | 0.6 | 28.7 | 6.5 (27%) | 82 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 2 | 2048 | 40.3 | **50.82** | 35.0 | 0.87 | 0.5 | 33.7 | 9.0 (22%) | 82 |
| 3 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | 1 | 512 | 22.0 | **23.29** | 29.3 | 1.33 | 0.5 | 28.7 | 6.3 (29%) | 86 |
| 3 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | 2 | 2048 | 37.2 | **55.07** | 34.8 | 0.94 | 0.4 | 33.6 | 8.0 (21%) | 86 |
| 4 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core --layer-ahead 256` | 1 | 512 | 23.1 | **22.21** | 45.8 | 1.99 | 0.9 | 45.7 | 0.2 (1%) | 83 |
| 4 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core --layer-ahead 256` | 2 | 2048 | 44.8 | **45.76** | 49.4 | 1.10 | 0.7 | 46.5 | 0.5 (1%) | 83 |
| 5 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 512 | 25.5 | **20.08** | 29.0 | 1.14 | 1.0 | 28.5 | 7.1 (28%) | 74 |
| 5 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 2048 | 51.5 | **39.73** | 34.6 | 0.67 | 1.6 | 33.6 | 8.4 (16%) | 74 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 1 | 512 | 24.3 | **21.03** | 29.3 | 1.20 | 0.6 | 28.8 | 6.9 (28%) | 82 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 2 | 2048 | 37.9 | **54.03** | 34.7 | 0.92 | 0.5 | 33.7 | 8.6 (23%) | 82 |
| 7 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | 1 | 512 | 21.6 | **23.70** | 29.2 | 1.35 | 0.5 | 28.7 | 7.0 (32%) | 86 |
| 7 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | 2 | 2048 | 36.6 | **55.93** | 34.8 | 0.95 | 0.4 | 33.7 | 7.9 (22%) | 86 |
| 8 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core --layer-ahead 256` | 1 | 512 | 20.6 | **24.91** | 45.0 | 2.19 | 0.9 | 45.8 | 0.4 (2%) | 82 |
| 8 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core --layer-ahead 256` | 2 | 2048 | 40.7 | **50.31** | 48.7 | 1.20 | 0.7 | 46.1 | 0.6 (2%) | 82 |
| 9 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 512 | 25.3 | **20.24** | 29.1 | 1.15 | 1.0 | 28.5 | 6.6 (26%) | 73 |
| 9 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 2048 | 53.4 | **38.36** | 34.8 | 0.65 | 1.6 | 33.5 | 8.9 (17%) | 73 |
| 10 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 1 | 512 | 24.9 | **20.60** | 29.4 | 1.18 | 0.6 | 28.7 | 6.6 (27%) | 82 |
| 10 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 2 | 2048 | 40.4 | **50.72** | 34.9 | 0.86 | 0.6 | 33.7 | 9.1 (23%) | 82 |
| 11 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | 1 | 512 | 21.8 | **23.49** | 29.3 | 1.35 | 0.5 | 28.7 | 7.0 (32%) | 88 |
| 11 | `hybrid --pin --no-expert-prefetch --gpu --ubatch 2048` | 2 | 2048 | 37.9 | **54.05** | 34.8 | 0.92 | 0.4 | 33.6 | 7.6 (20%) | 88 |
| 12 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core --layer-ahead 256` | 1 | 512 | 22.7 | **22.57** | 45.6 | 2.01 | 0.9 | 45.8 | 0.2 (1%) | 80 |
| 12 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core --layer-ahead 256` | 2 | 2048 | 46.4 | **44.13** | 50.9 | 1.10 | 0.7 | 47.0 | 0.3 (1%) | 80 |
