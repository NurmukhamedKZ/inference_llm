# stream-20261106-235412

date: 2026-11-06 23:54:12 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --offload-core hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --offload-core hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --offload-core
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork bf3550750 0 local changes)
power: 'AC Power'
swap: total = 4096.00M  used = 2481.75M  free = 1614.25M  (encrypted)
memory: System-wide memory free percentage: 79%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 160% of a core > 30% (spotlightknowled 95, cmux 32, 2.1.319 9, caveman-proxy 9, 2.1.319 7, NeptuneOneWallpa 6)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **3.89** | 5.01 | 144 | 19453 | 40.7 | 12.4 | 1189 | 2482 | 0 | 2.1 | 7.7 | 13.8 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **3.77** | 5.29 | 144 | 18931 | 40.5 | 9.6 | 1137 | 2482 | 0 | 1.4 | 7.9 | 13.8 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --offload-core` | **3.62** | 5.30 | 144 | 19520 | 40.6 | 10.5 | 1154 | 2482 | 0 | 1.9 | 8.1 | 13.7 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | **3.78** | 5.23 | 144 | 18249 | 40.4 | 10.1 | 1145 | 2482 | 0 | 1.5 | 7.7 | 13.9 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **3.46** | 5.06 | 144 | 20249 | 40.7 | 10.8 | 1142 | 2482 | 0 | 2.1 | 8.0 | 13.8 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --offload-core` | **3.70** | 5.28 | 144 | 19702 | 40.6 | 10.2 | 1201 | 2466 | 0 | 2.0 | 8.1 | 13.4 | – | 0 |
| 7 | `hybrid --pin --no-expert-prefetch` | **3.75** | 5.34 | 144 | 18753 | 40.5 | 10.1 | 1161 | 2458 | 0 | 2.5 | 7.7 | 13.7 | – | 0 |
| 8 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **3.80** | 5.29 | 144 | 19529 | 40.6 | 9.4 | 1178 | 2450 | 0 | 1.6 | 7.9 | 13.5 | – | 0 |
| 9 | `hybrid --pin --no-expert-prefetch --offload-core` | **3.89** | 5.39 | 144 | 19538 | 40.5 | 8.9 | 1207 | 2450 | 0 | 1.7 | 8.1 | 13.6 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 9.0 | **4.12** | 10.2 | 1.13 | 0.7 | 9.9 | 2.6 (29%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.8 | **4.53** | 9.7 | 1.10 | 0.8 | 9.5 | 2.9 (33%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.7 | **6.17** | 12.0 | 1.12 | 0.8 | 11.7 | 3.7 (34%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 37 | 8.5 | **4.34** | 10.1 | 1.19 | 0.8 | 9.8 | 2.2 (26%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 40 | 8.2 | **4.89** | 9.8 | 1.20 | 0.8 | 9.5 | 1.8 (23%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 3 | 66 | 10.3 | **6.40** | 12.0 | 1.16 | 0.8 | 11.7 | 3.0 (29%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --offload-core` | 1 | 37 | 9.0 | **4.10** | 10.1 | 1.12 | 0.6 | 9.9 | 2.7 (30%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --offload-core` | 2 | 40 | 8.2 | **4.85** | 9.8 | 1.19 | 0.6 | 9.5 | 2.0 (25%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --offload-core` | 3 | 66 | 9.7 | **6.79** | 12.0 | 1.24 | 0.6 | 11.7 | 2.8 (29%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.6 | **4.30** | 10.1 | 1.18 | 0.8 | 9.8 | 2.2 (25%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.5 | **4.68** | 9.7 | 1.14 | 0.8 | 9.5 | 2.5 (29%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.2 | **6.49** | 12.0 | 1.18 | 0.8 | 11.7 | 2.8 (28%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 37 | 9.0 | **4.10** | 10.2 | 1.13 | 0.8 | 9.9 | 2.6 (29%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 40 | 8.7 | **4.61** | 9.9 | 1.14 | 0.8 | 9.6 | 2.6 (30%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 3 | 66 | 10.5 | **6.26** | 12.1 | 1.15 | 0.8 | 11.8 | 2.9 (27%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --offload-core` | 1 | 37 | 9.3 | **4.00** | 10.2 | 1.10 | 0.6 | 9.9 | 2.9 (31%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --offload-core` | 2 | 40 | 8.0 | **4.97** | 9.8 | 1.22 | 0.6 | 9.5 | 2.1 (26%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --offload-core` | 3 | 66 | 9.8 | **6.74** | 12.1 | 1.23 | 0.6 | 11.7 | 2.6 (27%) | 13 |
| 7 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.8 | **4.21** | 10.1 | 1.15 | 0.8 | 9.8 | 2.3 (27%) | 13 |
| 7 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.3 | **4.81** | 9.8 | 1.17 | 0.8 | 9.5 | 2.4 (29%) | 13 |
| 7 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 9.7 | **6.83** | 12.0 | 1.24 | 0.8 | 11.7 | 2.5 (25%) | 13 |
| 8 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 37 | 8.7 | **4.26** | 10.2 | 1.17 | 0.8 | 9.9 | 2.3 (26%) | 13 |
| 8 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 40 | 8.2 | **4.87** | 9.8 | 1.19 | 0.8 | 9.5 | 1.9 (23%) | 13 |
| 8 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 3 | 66 | 10.1 | **6.51** | 12.0 | 1.19 | 0.8 | 11.7 | 3.0 (29%) | 13 |
| 9 | `hybrid --pin --no-expert-prefetch --offload-core` | 1 | 37 | 8.7 | **4.27** | 10.2 | 1.17 | 0.6 | 9.9 | 2.2 (25%) | 13 |
| 9 | `hybrid --pin --no-expert-prefetch --offload-core` | 2 | 40 | 7.9 | **5.04** | 9.8 | 1.23 | 0.6 | 9.5 | 1.9 (24%) | 13 |
| 9 | `hybrid --pin --no-expert-prefetch --offload-core` | 3 | 66 | 9.9 | **6.65** | 12.0 | 1.21 | 0.6 | 11.7 | 2.8 (28%) | 13 |
