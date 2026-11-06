# stream-20261106-231909

date: 2026-11-06 23:19:09 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ubatch 4096 hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --offload-core hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ubatch 4096 hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --offload-core hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ubatch 4096 hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --offload-core
lock: waited 15 s, held by: pid 67851, since 2026-11-06 23:10:21, zsh results/b7-threads-20261106-231021/run.sh results/b7-threads-20261106-231021
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork bf3550750 0 local changes)
power: 'AC Power'
swap: total = 4096.00M  used = 2609.75M  free = 1486.25M  (encrypted)
memory: System-wide memory free percentage: 83%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 44% of a core > 30% (2.1.319 23, caveman-proxy 8, sysmond 7, Activity Monitor 4, 2.1.319 2)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **4.35** | 5.33 | 144 | 17903 | 40.5 | 11.2 | 1207 | 2610 | 0 | 1.4 | 7.5 | 14.2 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | **4.23** | 5.39 | 144 | 19105 | 40.4 | 10.3 | 1247 | 2610 | 0 | 1.5 | 8.1 | 13.8 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **4.05** | 5.42 | 144 | 18369 | 40.3 | 10.0 | 1189 | 2586 | 0 | 1.2 | 7.7 | 14.1 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --offload-core` | **4.12** | 5.64 | 144 | 18107 | 40.4 | 10.1 | 1199 | 2586 | 0 | 1.4 | 7.9 | 14.1 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch` | **4.13** | 5.43 | 144 | 17576 | 40.2 | 9.8 | 1164 | 2586 | 0 | 1.1 | 7.4 | 14.4 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | **3.91** | 5.39 | 144 | 19153 | 40.4 | 9.5 | 1201 | 2586 | 0 | 1.7 | 8.1 | 13.8 | – | 0 |
| 7 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **3.98** | 5.34 | 144 | 18514 | 40.4 | 9.8 | 1189 | 2570 | 0 | 1.4 | 7.7 | 14.1 | – | 0 |
| 8 | `hybrid --pin --no-expert-prefetch --offload-core` | **4.03** | 5.29 | 144 | 18101 | 40.4 | 9.3 | 1190 | 2570 | 0 | 1.6 | 7.8 | 14.1 | – | 0 |
| 9 | `hybrid --pin --no-expert-prefetch` | **3.88** | 5.29 | 144 | 17883 | 40.2 | 9.8 | 1165 | 2562 | 0 | 1.6 | 7.4 | 14.3 | – | 0 |
| 10 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | **3.53** | 5.16 | 144 | 19397 | 40.6 | 10.0 | 1118 | 2562 | 0 | 2.5 | 8.6 | 13.8 | – | 0 |
| 11 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **3.88** | 5.47 | 144 | 18212 | 40.4 | 9.9 | 1181 | 2554 | 0 | 1.7 | 7.7 | 14.0 | – | 0 |
| 12 | `hybrid --pin --no-expert-prefetch --offload-core` | **4.01** | 5.50 | 144 | 17956 | 40.4 | 9.8 | 1180 | 2546 | 0 | 1.5 | 7.8 | 14.1 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.5 | **4.35** | 10.1 | 1.19 | 0.8 | 9.8 | 2.4 (29%) | 3 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.3 | **4.80** | 9.7 | 1.16 | 0.8 | 9.5 | 2.5 (30%) | 3 |
| 1 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.0 | **6.60** | 11.9 | 1.19 | 0.8 | 11.6 | 2.9 (29%) | 3 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 1 | 37 | 8.5 | **4.35** | 10.0 | 1.18 | 0.8 | 9.8 | 2.8 (32%) | 1 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 2 | 40 | 8.0 | **5.00** | 9.7 | 1.22 | 0.8 | 9.5 | 2.3 (29%) | 1 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 3 | 66 | 10.0 | **6.60** | 12.0 | 1.20 | 0.8 | 11.7 | 2.8 (28%) | 1 |
| 3 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 37 | 8.4 | **4.40** | 10.1 | 1.20 | 0.8 | 9.8 | 2.3 (27%) | 1 |
| 3 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 40 | 8.2 | **4.90** | 9.7 | 1.19 | 0.8 | 9.4 | 2.5 (30%) | 1 |
| 3 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 3 | 66 | 9.8 | **6.72** | 11.9 | 1.22 | 0.8 | 11.7 | 2.6 (27%) | 1 |
| 4 | `hybrid --pin --no-expert-prefetch --offload-core` | 1 | 37 | 8.3 | **4.47** | 10.1 | 1.22 | 0.6 | 9.8 | 2.2 (27%) | 2 |
| 4 | `hybrid --pin --no-expert-prefetch --offload-core` | 2 | 40 | 7.8 | **5.11** | 9.7 | 1.24 | 0.6 | 9.5 | 2.4 (30%) | 2 |
| 4 | `hybrid --pin --no-expert-prefetch --offload-core` | 3 | 66 | 9.3 | **7.13** | 11.9 | 1.29 | 0.6 | 11.6 | 2.6 (28%) | 2 |
| 5 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.3 | **4.44** | 10.0 | 1.19 | 0.8 | 9.7 | 2.3 (28%) | 2 |
| 5 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.1 | **4.95** | 9.7 | 1.20 | 0.8 | 9.5 | 2.2 (27%) | 2 |
| 5 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 9.9 | **6.67** | 11.9 | 1.20 | 0.8 | 11.6 | 2.8 (28%) | 2 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 1 | 37 | 8.5 | **4.36** | 10.1 | 1.19 | 0.8 | 9.8 | 2.5 (30%) | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 2 | 40 | 8.2 | **4.91** | 9.8 | 1.20 | 0.8 | 9.5 | 2.1 (25%) | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 3 | 66 | 9.9 | **6.67** | 12.0 | 1.22 | 0.8 | 11.7 | 2.4 (24%) | 0 |
| 7 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 37 | 8.7 | **4.26** | 10.1 | 1.17 | 0.8 | 9.8 | 2.6 (29%) | 1 |
| 7 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 40 | 8.1 | **4.93** | 9.8 | 1.20 | 0.8 | 9.4 | 1.9 (24%) | 1 |
| 7 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 3 | 66 | 10.0 | **6.63** | 12.0 | 1.20 | 0.8 | 11.7 | 2.6 (27%) | 1 |
| 8 | `hybrid --pin --no-expert-prefetch --offload-core` | 1 | 37 | 8.5 | **4.33** | 10.1 | 1.18 | 0.6 | 9.8 | 2.2 (26%) | 2 |
| 8 | `hybrid --pin --no-expert-prefetch --offload-core` | 2 | 40 | 8.4 | **4.74** | 9.7 | 1.16 | 0.5 | 9.5 | 2.1 (25%) | 2 |
| 8 | `hybrid --pin --no-expert-prefetch --offload-core` | 3 | 66 | 10.0 | **6.57** | 11.9 | 1.19 | 0.5 | 11.6 | 2.7 (27%) | 2 |
| 9 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.5 | **4.35** | 10.0 | 1.18 | 0.8 | 9.7 | 2.1 (24%) | 0 |
| 9 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.5 | **4.70** | 9.7 | 1.14 | 0.8 | 9.5 | 2.6 (30%) | 0 |
| 9 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.0 | **6.57** | 11.9 | 1.19 | 0.8 | 11.6 | 3.0 (29%) | 0 |
| 10 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 1 | 37 | 8.8 | **4.20** | 10.1 | 1.15 | 0.8 | 9.8 | 2.2 (25%) | 13 |
| 10 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 2 | 40 | 8.3 | **4.83** | 9.8 | 1.19 | 0.8 | 9.6 | 2.1 (25%) | 13 |
| 10 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 3 | 66 | 10.6 | **6.22** | 12.1 | 1.14 | 0.8 | 11.8 | 3.0 (29%) | 13 |
| 11 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 37 | 8.2 | **4.52** | 10.1 | 1.23 | 0.8 | 9.8 | 2.2 (27%) | 0 |
| 11 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 40 | 8.1 | **4.96** | 9.7 | 1.20 | 0.8 | 9.5 | 2.3 (28%) | 0 |
| 11 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 3 | 66 | 9.9 | **6.68** | 11.9 | 1.21 | 0.8 | 11.7 | 2.9 (30%) | 0 |
| 12 | `hybrid --pin --no-expert-prefetch --offload-core` | 1 | 37 | 8.4 | **4.42** | 10.1 | 1.20 | 0.6 | 9.8 | 2.3 (27%) | 0 |
| 12 | `hybrid --pin --no-expert-prefetch --offload-core` | 2 | 40 | 7.7 | **5.19** | 9.7 | 1.26 | 0.6 | 9.5 | 2.2 (29%) | 0 |
| 12 | `hybrid --pin --no-expert-prefetch --offload-core` | 3 | 66 | 10.0 | **6.63** | 11.9 | 1.20 | 0.6 | 11.7 | 2.8 (28%) | 0 |
