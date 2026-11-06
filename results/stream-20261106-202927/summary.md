# stream-20261106-202927

date: 2026-11-06 20:29:27 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 4 2-2 -- hybrid --pin --ubatch 2048 hybrid --pin --ubatch 2048 --layer-ahead 256 hybrid --pin --gpu --ubatch 2048 hybrid --pin --gpu --ubatch 2048 --layer-ahead 256 hybrid --pin --gpu hybrid --pin --ubatch 2048 hybrid --pin --ubatch 2048 --layer-ahead 256 hybrid --pin --gpu --ubatch 2048 hybrid --pin --gpu --ubatch 2048 --layer-ahead 256 hybrid --pin --gpu
lock: waited 259 s, held by: pid 33856, since 2026-11-06 20:24:43, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin hybrid --pin --resident-first hybrid --pin hybrid --pin --resident-first
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2048.19M  free = 1023.81M  (encrypted)
memory: System-wide memory free percentage: 75%
prompts: data/prefill_prompts.txt 2-2, 4 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --ubatch 2048` | **2.88** | 42.31 | 4 | 29351 | 41.9 | 12.3 | 876 | 2048 | 0 | 1.3 | 7.8 | 13.5 | – | 0 |
| 2 | `hybrid --pin --ubatch 2048 --layer-ahead 256` | **2.96** | 47.42 | 4 | 29838 | 54.2 | 2.3 | 1266 | 2048 | 0 | 0.9 | 7.9 | 13.7 | – | 0 |
| 3 | `hybrid --pin --gpu --ubatch 2048` | **2.40** | 55.59 | 4 | 30058 | 42.0 | 10.5 | 1295 | 2024 | 0 | 1.5 | 9.9 | 13.3 | – | 0 |
| 4 | `hybrid --pin --gpu --ubatch 2048 --layer-ahead 256` | **2.56** | 38.98 | 4 | 30172 | 55.5 | 2.4 | 1374 | 2024 | 0 | 1.0 | 9.5 | 14.1 | – | 0 |
| 5 | `hybrid --pin --gpu` | **2.58** | 24.87 | 4 | 27210 | 110.6 | 27.9 | 1274 | 2016 | 0 | 2.2 | 7.9 | 13.9 | – | 0 |
| 6 | `hybrid --pin --ubatch 2048` | **2.87** | 40.47 | 4 | 29623 | 41.9 | 12.8 | 860 | 2016 | 0 | 2.0 | 8.3 | 13.9 | – | 0 |
| 7 | `hybrid --pin --ubatch 2048 --layer-ahead 256` | **2.61** | 44.80 | 4 | 30281 | 54.0 | 2.9 | 1138 | 2000 | 0 | 1.1 | 8.0 | 13.0 | – | 0 |
| 8 | `hybrid --pin --gpu --ubatch 2048` | **2.50** | 55.10 | 4 | 30650 | 42.0 | 10.9 | 1220 | 2000 | 0 | 1.0 | 9.6 | 12.8 | – | 0 |
| 9 | `hybrid --pin --gpu --ubatch 2048 --layer-ahead 256` | **2.21** | 39.43 | 4 | 30740 | 57.8 | 3.3 | 1364 | 2000 | 0 | 1.2 | 9.6 | 13.3 | – | 0 |
| 10 | `hybrid --pin --gpu` | **2.76** | 25.04 | 4 | 28534 | 110.6 | 28.1 | 1309 | 1992 | 0 | 2.0 | 8.5 | 13.3 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --ubatch 2048` | 2 | 2048 | 48.4 | **42.31** | 34.6 | 0.71 | 1.5 | 33.5 | 9.1 (19%) | 11 |
| 2 | `hybrid --pin --ubatch 2048 --layer-ahead 256` | 2 | 2048 | 43.2 | **47.42** | 45.6 | 1.06 | 1.8 | 45.9 | 0.2 (1%) | 1 |
| 3 | `hybrid --pin --gpu --ubatch 2048` | 2 | 2048 | 36.8 | **55.59** | 35.0 | 0.95 | 0.4 | 33.7 | 8.1 (22%) | 47 |
| 4 | `hybrid --pin --gpu --ubatch 2048 --layer-ahead 256` | 2 | 2048 | 52.5 | **38.98** | 56.7 | 1.08 | 0.4 | 47.2 | 0.2 (0%) | 84 |
| 5 | `hybrid --pin --gpu` | 2 | 2048 | 82.3 | **24.87** | 104.2 | 1.27 | 0.5 | 102.2 | 25.7 (31%) | 85 |
| 6 | `hybrid --pin --ubatch 2048` | 2 | 2048 | 50.6 | **40.47** | 34.6 | 0.68 | 1.5 | 33.5 | 10.3 (20%) | 60 |
| 7 | `hybrid --pin --ubatch 2048 --layer-ahead 256` | 2 | 2048 | 45.7 | **44.80** | 45.7 | 1.00 | 1.8 | 45.7 | 0.2 (1%) | 7 |
| 8 | `hybrid --pin --gpu --ubatch 2048` | 2 | 2048 | 37.2 | **55.10** | 35.0 | 0.94 | 0.4 | 33.7 | 8.3 (22%) | 51 |
| 9 | `hybrid --pin --gpu --ubatch 2048 --layer-ahead 256` | 2 | 2048 | 51.9 | **39.43** | 57.9 | 1.12 | 0.4 | 49.5 | 0.7 (1%) | 78 |
| 10 | `hybrid --pin --gpu` | 2 | 2048 | 81.8 | **25.03** | 104.4 | 1.28 | 0.6 | 102.3 | 25.6 (31%) | 81 |
