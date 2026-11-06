# stream-20261106-215432

date: 2026-11-06 21:54:32 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 4 1-2 -- hybrid --pin hybrid --pin --ubatch 2048 hybrid --pin --ubatch 2048 --offload-core hybrid --pin --gpu --ubatch 2048 hybrid --pin --ubatch 2048 --offload-core --layer-ahead 256 hybrid --pin --ubatch 2048 hybrid --pin --ubatch 2048 --offload-core hybrid --pin --gpu --ubatch 2048 hybrid --pin --ubatch 2048 --offload-core --layer-ahead 256
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork eeb976f5a 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2334.00M  free = 738.00M  (encrypted)
memory: System-wide memory free percentage: 64%
prompts: data/prefill_prompts.txt 1-2, 4 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **2.51** | 18.13 | 8 | 31036 | 139.7 | 41.3 | 969 | 2334 | 0 | 4.6 | 8.5 | 12.8 | – | 0 |
| 2 | `hybrid --pin --ubatch 2048` | **1.64** | 22.37 | 8 | 32972 | 70.9 | 26.9 | 754 | 2326 | 0 | 5.2 | 8.4 | 12.6 | – | 0 |
| 3 | `hybrid --pin --ubatch 2048 --offload-core` | **1.76** | 26.83 | 8 | 33619 | 71.0 | 25.4 | 867 | 2684 | 29596 | 6.7 | 10.2 | 11.4 | – | 0 |
| 4 | `hybrid --pin --gpu --ubatch 2048` | **2.28** | 38.91 | 8 | 33134 | 70.9 | 19.5 | 1195 | 2676 | 0 | 2.3 | 9.6 | 12.6 | – | 0 |
| 5 | `hybrid --pin --ubatch 2048 --offload-core --layer-ahead 256` | **2.21** | 26.63 | 8 | 32688 | 108.1 | 5.4 | 1246 | 2652 | 0 | 3.2 | 9.7 | 12.6 | – | 0 |
| 6 | `hybrid --pin --ubatch 2048` | **2.37** | 27.42 | 8 | 31446 | 70.6 | 22.2 | 874 | 2580 | 0 | 3.0 | 8.4 | 13.3 | – | 0 |
| 7 | `hybrid --pin --ubatch 2048 --offload-core` | **2.10** | 28.55 | 8 | 33070 | 71.0 | 24.7 | 919 | 2695 | 11432 | 5.7 | 10.2 | 11.9 | – | 0 |
| 8 | `hybrid --pin --gpu --ubatch 2048` | **2.46** | 36.09 | 8 | 33153 | 70.9 | 19.8 | 1070 | 2695 | 12 | 1.9 | 9.6 | 13.2 | – | 0 |
| 9 | `hybrid --pin --ubatch 2048 --offload-core --layer-ahead 256` | **2.36** | 21.19 | 8 | 32648 | 113.1 | 6.2 | 1126 | 2671 | 0 | 3.7 | 10.0 | 13.2 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | 1 | 512 | 27.3 | **18.76** | 29.3 | 1.07 | 1.0 | 28.8 | 7.9 (29%) | 70 |
| 1 | `hybrid --pin` | 2 | 2048 | 113.9 | **17.98** | 105.0 | 0.92 | 1.2 | 102.6 | 30.7 (27%) | 70 |
| 2 | `hybrid --pin --ubatch 2048` | 1 | 512 | 33.1 | **15.46** | 29.7 | 0.90 | 1.2 | 28.9 | 9.6 (29%) | 47 |
| 2 | `hybrid --pin --ubatch 2048` | 2 | 2048 | 81.3 | **25.18** | 35.0 | 0.43 | 1.8 | 33.7 | 14.5 (18%) | 47 |
| 3 | `hybrid --pin --ubatch 2048 --offload-core` | 1 | 512 | 37.0 | **13.84** | 32.9 | 0.89 | 0.5 | 29.0 | 9.4 (25%) | 76 |
| 3 | `hybrid --pin --ubatch 2048 --offload-core` | 2 | 2048 | 58.4 | **35.04** | 38.2 | 0.65 | 0.6 | 33.7 | 12.4 (21%) | 76 |
| 4 | `hybrid --pin --gpu --ubatch 2048` | 1 | 512 | 22.5 | **22.71** | 29.4 | 1.30 | 0.5 | 28.9 | 7.5 (33%) | 85 |
| 4 | `hybrid --pin --gpu --ubatch 2048` | 2 | 2048 | 43.3 | **47.35** | 35.4 | 0.82 | 0.5 | 33.7 | 9.0 (21%) | 85 |
| 5 | `hybrid --pin --ubatch 2048 --offload-core --layer-ahead 256` | 1 | 512 | 28.3 | **18.07** | 49.8 | 1.76 | 0.7 | 47.5 | 0.7 (3%) | 80 |
| 5 | `hybrid --pin --ubatch 2048 --offload-core --layer-ahead 256` | 2 | 2048 | 67.8 | **30.20** | 63.6 | 0.94 | 0.5 | 52.3 | 2.1 (3%) | 80 |
| 6 | `hybrid --pin --ubatch 2048` | 1 | 512 | 26.4 | **19.42** | 29.2 | 1.11 | 1.0 | 28.7 | 7.6 (29%) | 66 |
| 6 | `hybrid --pin --ubatch 2048` | 2 | 2048 | 67.0 | **30.56** | 34.8 | 0.52 | 1.7 | 33.6 | 11.9 (18%) | 66 |
| 7 | `hybrid --pin --ubatch 2048 --offload-core` | 1 | 512 | 27.5 | **18.60** | 30.6 | 1.11 | 0.5 | 28.9 | 8.0 (29%) | 77 |
| 7 | `hybrid --pin --ubatch 2048 --offload-core` | 2 | 2048 | 62.2 | **32.95** | 37.1 | 0.60 | 0.8 | 33.7 | 13.2 (21%) | 77 |
| 8 | `hybrid --pin --gpu --ubatch 2048` | 1 | 512 | 22.8 | **22.50** | 29.5 | 1.30 | 0.5 | 28.9 | 7.5 (33%) | 86 |
| 8 | `hybrid --pin --gpu --ubatch 2048` | 2 | 2048 | 48.2 | **42.51** | 34.9 | 0.72 | 0.5 | 33.7 | 9.4 (20%) | 86 |
| 9 | `hybrid --pin --ubatch 2048 --offload-core --layer-ahead 256` | 1 | 512 | 38.6 | **13.25** | 56.9 | 1.47 | 0.6 | 50.4 | 1.1 (3%) | 78 |
| 9 | `hybrid --pin --ubatch 2048 --offload-core --layer-ahead 256` | 2 | 2048 | 82.2 | **24.92** | 69.5 | 0.85 | 0.5 | 54.4 | 2.4 (3%) | 78 |
