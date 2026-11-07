# stream-20261107-092926

date: 2026-11-07 09:29:26 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --touch-threads 1 hybrid --pin --no-expert-prefetch --touch-threads 2 hybrid --pin --no-expert-prefetch --touch-threads 4 observe --pin --no-expert-prefetch --touch-threads 4 hybrid --pin --no-expert-prefetch
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork c68618a25 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1772.88M  free = 1299.12M  (encrypted)
memory: System-wide memory free percentage: 75%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **4.24** | 4.73 | 64 | 18873 | 28.8 | 7.5 | 1235 | 1773 | 0 | 0.9 | 7.5 | 13.8 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --touch-threads 1` | **3.92** | 4.87 | 64 | 19006 | 28.5 | 6.9 | 1226 | 1773 | 0 | 1.4 | 7.6 | 14.8 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --touch-threads 2` | **4.09** | 4.62 | 64 | 20213 | 28.6 | 7.6 | 1257 | 1773 | 0 | 1.1 | 7.9 | 14.5 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --touch-threads 4` | **4.06** | 4.72 | 64 | 18991 | 28.6 | 7.4 | 1232 | 1773 | 0 | 1.1 | 7.6 | 14.6 | – | 0 |
| 5 | `observe --pin --no-expert-prefetch --touch-threads 4` | **1.86** | 1.49 | 64 | 20693 | 0.0 | 0.0 | 484 | 1773 | 0 | 2.6 | 7.6 | 14.6 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch` | **4.18** | 4.56 | 64 | 19682 | 28.6 | 7.2 | 1228 | 1773 | 0 | 1.1 | 8.0 | 13.9 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.3 | **4.45** | 10.1 | 1.21 | 0.8 | 9.8 | 2.3 (27%) | 0 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.0 | **5.02** | 9.7 | 1.22 | 0.8 | 9.5 | 2.4 (30%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --touch-threads 1` | 1 | 37 | 7.9 | **4.67** | 10.1 | 1.27 | 0.8 | 9.8 | 2.1 (27%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --touch-threads 1` | 2 | 40 | 7.9 | **5.06** | 9.8 | 1.23 | 0.8 | 9.5 | 2.1 (26%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --touch-threads 2` | 1 | 37 | 8.3 | **4.47** | 10.1 | 1.22 | 0.8 | 9.8 | 2.3 (27%) | 3 |
| 3 | `hybrid --pin --no-expert-prefetch --touch-threads 2` | 2 | 40 | 8.4 | **4.76** | 9.7 | 1.16 | 0.8 | 9.5 | 2.7 (32%) | 3 |
| 4 | `hybrid --pin --no-expert-prefetch --touch-threads 4` | 1 | 37 | 8.2 | **4.50** | 10.1 | 1.23 | 0.8 | 9.8 | 2.3 (29%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --touch-threads 4` | 2 | 40 | 8.1 | **4.95** | 9.7 | 1.21 | 0.8 | 9.5 | 2.6 (32%) | 0 |
| 5 | `observe --pin --no-expert-prefetch --touch-threads 4` | 1 | 37 | 25.7 | **1.44** | 10.6 | 0.41 | 0.3 | 0.0 | 0.0 (0%) | 0 |
| 5 | `observe --pin --no-expert-prefetch --touch-threads 4` | 2 | 40 | 26.0 | **1.54** | 10.3 | 0.40 | 0.3 | 0.0 | 0.0 (0%) | 0 |
| 6 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.4 | **4.39** | 10.1 | 1.20 | 0.8 | 9.8 | 2.4 (28%) | 2 |
| 6 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.5 | **4.72** | 9.8 | 1.15 | 0.8 | 9.5 | 2.4 (29%) | 2 |
