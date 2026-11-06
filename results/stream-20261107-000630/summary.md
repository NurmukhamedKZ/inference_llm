# stream-20261107-000630

date: 2026-11-07 00:06:30 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork bf3550750 0 local changes)
power: 'AC Power'
swap: total = 4096.00M  used = 2449.75M  free = 1646.25M  (encrypted)
memory: System-wide memory free percentage: 76%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 64% of a core > 30% (cmux 24, launchd 14, caveman-proxy 10, 2.1.319 10, NeptuneOneWallpa 6)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **4.19** | 5.20 | 144 | 19103 | 40.5 | 10.5 | 1216 | 2450 | 0 | 1.6 | 7.7 | 13.8 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | **3.47** | 5.31 | 144 | 24160 | 41.3 | 10.5 | 1270 | 2450 | 0 | 2.6 | 9.8 | 12.0 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch` | **3.93** | 5.29 | 144 | 18546 | 40.5 | 9.7 | 1168 | 2450 | 0 | 1.2 | 7.8 | 14.0 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | **3.39** | 5.44 | 144 | 23662 | 41.2 | 9.6 | 1232 | 2450 | 0 | 2.6 | 9.8 | 12.1 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch` | **3.96** | 5.30 | 144 | 18506 | 40.4 | 9.9 | 1153 | 2450 | 0 | 1.2 | 7.7 | 13.9 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | **3.48** | 5.25 | 144 | 23470 | 41.2 | 11.1 | 1240 | 2450 | 0 | 2.5 | 9.7 | 12.0 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 9.2 | **4.02** | 10.1 | 1.10 | 0.8 | 9.9 | 2.8 (31%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.2 | **4.90** | 9.8 | 1.20 | 0.8 | 9.5 | 2.1 (26%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.1 | **6.51** | 12.0 | 1.18 | 0.8 | 11.7 | 2.8 (28%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 1 | 37 | 8.6 | **4.30** | 10.3 | 1.20 | 0.6 | 10.1 | 2.4 (28%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 2 | 40 | 8.1 | **4.95** | 9.9 | 1.23 | 0.6 | 9.6 | 2.1 (27%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 3 | 66 | 10.2 | **6.45** | 12.4 | 1.21 | 0.6 | 12.0 | 2.8 (27%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.7 | **4.25** | 10.1 | 1.16 | 0.8 | 9.8 | 2.5 (29%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.2 | **4.89** | 9.8 | 1.19 | 0.8 | 9.5 | 1.9 (24%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.2 | **6.49** | 12.0 | 1.18 | 0.8 | 11.7 | 2.9 (28%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 1 | 37 | 8.2 | **4.51** | 10.3 | 1.26 | 0.6 | 10.0 | 2.0 (25%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 2 | 40 | 8.2 | **4.87** | 9.9 | 1.21 | 0.6 | 9.6 | 2.2 (27%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 3 | 66 | 9.9 | **6.70** | 12.3 | 1.25 | 0.6 | 12.0 | 2.5 (26%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.7 | **4.27** | 10.1 | 1.17 | 0.8 | 9.8 | 2.3 (26%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.3 | **4.83** | 9.7 | 1.17 | 0.8 | 9.5 | 2.3 (28%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.0 | **6.57** | 12.0 | 1.19 | 0.8 | 11.7 | 2.8 (28%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 1 | 37 | 8.6 | **4.32** | 10.3 | 1.21 | 0.6 | 10.0 | 2.3 (27%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 2 | 40 | 8.3 | **4.83** | 9.9 | 1.20 | 0.6 | 9.6 | 2.2 (27%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 2048 --offload-core` | 3 | 66 | 10.4 | **6.36** | 12.4 | 1.19 | 0.6 | 12.0 | 3.2 (31%) | 13 |
