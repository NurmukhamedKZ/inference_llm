# stream-20261107-091953

date: 2026-11-07 09:19:53 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --skip-resident 4 hybrid --pin --no-expert-prefetch --skip-resident 8 hybrid --pin --no-expert-prefetch --skip-resident 16 hybrid --pin --no-expert-prefetch --touch-threads 2 hybrid --pin --no-expert-prefetch --touch-threads 4 observe --pin --no-expert-prefetch --touch-threads 4 hybrid --pin --no-expert-prefetch
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork c68618a25 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1772.88M  free = 1299.12M  (encrypted)
memory: System-wide memory free percentage: 74%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **4.24** | 4.89 | 64 | 18718 | 28.4 | 6.3 | 1272 | 1773 | 0 | 0.8 | 7.5 | 14.0 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --skip-resident 4` | **3.27** | 4.52 | 64 | 18573 | 28.4 | 7.0 | 1081 | 1773 | 0 | 1.7 | 7.5 | 13.9 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --skip-resident 8` | **2.96** | 4.71 | 64 | 18621 | 28.4 | 6.1 | 1062 | 1773 | 0 | 1.7 | 7.6 | 13.9 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --skip-resident 16` | **2.36** | 4.65 | 64 | 18914 | 28.5 | 6.1 | 801 | 1773 | 0 | 2.0 | 7.8 | 13.9 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --touch-threads 2` | **3.67** | 4.63 | 64 | 18910 | 28.4 | 6.2 | 1156 | 1773 | 0 | 1.3 | 7.5 | 18.6 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --touch-threads 4` | **3.71** | 4.54 | 64 | 18595 | 28.5 | 6.2 | 1116 | 1773 | 0 | 1.6 | 7.5 | 18.7 | – | 0 |
| 7 | `observe --pin --no-expert-prefetch --touch-threads 4` | **1.82** | 1.43 | 64 | 20716 | 0.0 | 0.0 | 458 | 1773 | 0 | 2.6 | 8.1 | 19.1 | – | 0 |
| 8 | `hybrid --pin --no-expert-prefetch` | **4.36** | 4.83 | 64 | 18686 | 28.5 | 6.8 | 1254 | 1773 | 0 | 0.7 | 7.5 | 14.0 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.0 | **4.63** | 10.1 | 1.26 | 0.8 | 9.8 | 2.0 (25%) | 0 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 7.8 | **5.15** | 9.7 | 1.26 | 0.8 | 9.5 | 2.0 (26%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --skip-resident 4` | 1 | 37 | 8.5 | **4.33** | 10.1 | 1.18 | 0.8 | 9.8 | 1.8 (21%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --skip-resident 4` | 2 | 40 | 8.5 | **4.71** | 9.7 | 1.14 | 0.8 | 9.5 | 2.6 (30%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --skip-resident 8` | 1 | 37 | 8.1 | **4.58** | 10.1 | 1.25 | 0.8 | 9.8 | 1.8 (23%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --skip-resident 8` | 2 | 40 | 8.3 | **4.84** | 9.7 | 1.18 | 0.8 | 9.5 | 1.9 (23%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --skip-resident 16` | 1 | 37 | 8.2 | **4.50** | 10.1 | 1.23 | 0.8 | 9.8 | 1.7 (21%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --skip-resident 16` | 2 | 40 | 8.3 | **4.81** | 9.8 | 1.18 | 0.9 | 9.5 | 2.3 (28%) | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --touch-threads 2` | 1 | 37 | 8.5 | **4.35** | 10.1 | 1.19 | 0.8 | 9.8 | 2.1 (25%) | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --touch-threads 2` | 2 | 40 | 8.1 | **4.93** | 9.7 | 1.20 | 0.8 | 9.5 | 1.8 (22%) | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --touch-threads 4` | 1 | 37 | 8.8 | **4.23** | 10.2 | 1.16 | 0.8 | 9.8 | 1.7 (20%) | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --touch-threads 4` | 2 | 40 | 8.2 | **4.87** | 9.7 | 1.19 | 0.8 | 9.5 | 2.1 (25%) | 0 |
| 7 | `observe --pin --no-expert-prefetch --touch-threads 4` | 1 | 37 | 27.9 | **1.33** | 10.6 | 0.38 | 0.3 | 0.0 | 0.0 (0%) | 0 |
| 7 | `observe --pin --no-expert-prefetch --touch-threads 4` | 2 | 40 | 26.0 | **1.54** | 10.3 | 0.40 | 0.3 | 0.0 | 0.0 (0%) | 0 |
| 8 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.0 | **4.62** | 10.0 | 1.25 | 0.8 | 9.8 | 2.3 (29%) | 0 |
| 8 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 7.9 | **5.06** | 9.7 | 1.23 | 0.8 | 9.5 | 2.2 (28%) | 0 |
