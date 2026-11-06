# stream-20261106-223748

date: 2026-11-06 22:37:48 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ubatch 4096 hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --offload-core hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ubatch 4096 hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --offload-core hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ubatch 4096 hybrid --pin --no-expert-prefetch --ubatch 2048 hybrid --pin --no-expert-prefetch --offload-core
lock: waited 4 s, held by: pid 17830, since 2026-11-06 22:34:50, zsh results/b7-tpool-20261106-223450/run.sh results/b7-tpool-20261106-223450
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork bf3550750 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1970.44M  free = 1101.56M  (encrypted)
memory: System-wide memory free percentage: 78%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 55% of a core > 30% (2.1.319 25, 2.1.319 16, caveman-proxy 7, 2.1.319 6, com.apple.Driver 1)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **3.74** | 5.26 | 144 | 19688 | 40.6 | 11.1 | 1174 | 1970 | 0 | 1.6 | 7.5 | 13.6 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | **3.66** | 5.17 | 144 | 21357 | 40.8 | 10.8 | 1208 | 1970 | 0 | 1.7 | 8.1 | 13.0 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **3.75** | 5.18 | 144 | 20493 | 40.7 | 11.4 | 1180 | 1970 | 0 | 1.8 | 7.7 | 13.5 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --offload-core` | **3.86** | 5.52 | 144 | 20298 | 40.7 | 9.6 | 1258 | 1970 | 0 | 1.8 | 7.8 | 13.4 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch` | **3.97** | 5.35 | 144 | 19417 | 40.5 | 9.5 | 1208 | 1962 | 0 | 1.9 | 7.4 | 13.7 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | **3.60** | 5.21 | 144 | 21317 | 40.8 | 10.7 | 1216 | 1962 | 0 | 2.4 | 8.1 | 13.1 | – | 0 |
| 7 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **3.73** | 5.34 | 144 | 20311 | 40.7 | 10.0 | 1196 | 1962 | 0 | 1.7 | 7.7 | 13.3 | – | 0 |
| 8 | `hybrid --pin --no-expert-prefetch --offload-core` | **3.50** | 5.36 | 144 | 21149 | 40.9 | 9.9 | 1212 | 1962 | 0 | 2.8 | 8.2 | 13.4 | – | 0 |
| 9 | `hybrid --pin --no-expert-prefetch` | **3.43** | 5.07 | 144 | 21627 | 40.9 | 11.0 | 1197 | 1946 | 0 | 2.1 | 8.1 | 13.1 | – | 0 |
| 10 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | **3.56** | 5.12 | 144 | 22239 | 41.0 | 11.0 | 1210 | 1946 | 0 | 2.3 | 8.3 | 12.5 | – | 0 |
| 11 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | **3.89** | 5.20 | 144 | 21026 | 40.8 | 10.9 | 1255 | 1946 | 0 | 1.4 | 8.0 | 13.1 | – | 0 |
| 12 | `hybrid --pin --no-expert-prefetch --offload-core` | **3.56** | 5.22 | 144 | 21398 | 40.8 | 10.3 | 1218 | 1946 | 0 | 2.5 | 8.1 | 13.0 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.8 | **4.21** | 10.1 | 1.15 | 0.8 | 9.9 | 2.7 (31%) | 3 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.3 | **4.80** | 9.8 | 1.17 | 0.8 | 9.5 | 2.3 (28%) | 3 |
| 1 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.1 | **6.57** | 12.0 | 1.19 | 0.8 | 11.7 | 3.0 (30%) | 3 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 1 | 37 | 8.8 | **4.21** | 10.2 | 1.16 | 0.8 | 9.9 | 2.5 (29%) | 3 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 2 | 40 | 8.5 | **4.69** | 9.9 | 1.16 | 0.8 | 9.6 | 2.8 (33%) | 3 |
| 2 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 3 | 66 | 10.3 | **6.39** | 12.1 | 1.17 | 0.8 | 11.8 | 2.9 (28%) | 3 |
| 3 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 37 | 8.8 | **4.22** | 10.2 | 1.16 | 0.8 | 9.9 | 2.6 (30%) | 3 |
| 3 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 40 | 8.6 | **4.65** | 9.8 | 1.14 | 0.8 | 9.6 | 2.7 (32%) | 3 |
| 3 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 3 | 66 | 10.2 | **6.45** | 12.1 | 1.18 | 0.8 | 11.8 | 3.0 (29%) | 3 |
| 4 | `hybrid --pin --no-expert-prefetch --offload-core` | 1 | 37 | 8.1 | **4.56** | 10.2 | 1.25 | 0.6 | 9.9 | 2.4 (29%) | 3 |
| 4 | `hybrid --pin --no-expert-prefetch --offload-core` | 2 | 40 | 7.8 | **5.15** | 9.8 | 1.26 | 0.6 | 9.5 | 2.1 (27%) | 3 |
| 4 | `hybrid --pin --no-expert-prefetch --offload-core` | 3 | 66 | 10.0 | **6.57** | 12.1 | 1.21 | 0.6 | 11.8 | 2.6 (26%) | 3 |
| 5 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.6 | **4.31** | 10.1 | 1.18 | 0.8 | 9.9 | 2.3 (26%) | 3 |
| 5 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.0 | **4.99** | 9.8 | 1.22 | 0.8 | 9.5 | 2.4 (29%) | 3 |
| 5 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.1 | **6.53** | 12.1 | 1.19 | 0.8 | 11.7 | 2.5 (25%) | 3 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 1 | 37 | 8.6 | **4.29** | 10.2 | 1.19 | 0.8 | 9.9 | 2.2 (25%) | 3 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 2 | 40 | 8.4 | **4.76** | 9.9 | 1.18 | 0.8 | 9.6 | 2.5 (29%) | 3 |
| 6 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 3 | 66 | 10.4 | **6.34** | 12.1 | 1.17 | 0.8 | 11.8 | 3.3 (32%) | 3 |
| 7 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 37 | 8.7 | **4.28** | 10.2 | 1.18 | 0.8 | 9.9 | 2.7 (31%) | 3 |
| 7 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 40 | 8.2 | **4.89** | 9.8 | 1.20 | 0.8 | 9.6 | 2.0 (25%) | 3 |
| 7 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 3 | 66 | 9.9 | **6.65** | 12.1 | 1.22 | 0.8 | 11.8 | 3.1 (31%) | 3 |
| 8 | `hybrid --pin --no-expert-prefetch --offload-core` | 1 | 37 | 8.7 | **4.27** | 10.2 | 1.18 | 0.5 | 9.9 | 2.5 (28%) | 13 |
| 8 | `hybrid --pin --no-expert-prefetch --offload-core` | 2 | 40 | 8.7 | **4.61** | 9.9 | 1.14 | 0.6 | 9.6 | 2.9 (34%) | 13 |
| 8 | `hybrid --pin --no-expert-prefetch --offload-core` | 3 | 66 | 9.3 | **7.08** | 12.2 | 1.31 | 0.6 | 11.8 | 2.4 (25%) | 13 |
| 9 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 9.0 | **4.10** | 10.3 | 1.14 | 0.8 | 10.0 | 2.6 (29%) | 13 |
| 9 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.7 | **4.60** | 9.9 | 1.14 | 0.9 | 9.7 | 2.4 (27%) | 13 |
| 9 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.5 | **6.29** | 12.1 | 1.15 | 0.8 | 11.8 | 3.0 (29%) | 13 |
| 10 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 1 | 37 | 9.0 | **4.11** | 10.3 | 1.14 | 0.8 | 10.0 | 2.4 (27%) | 13 |
| 10 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 2 | 40 | 8.7 | **4.58** | 9.9 | 1.14 | 0.8 | 9.7 | 2.6 (30%) | 13 |
| 10 | `hybrid --pin --no-expert-prefetch --ubatch 4096` | 3 | 66 | 10.2 | **6.48** | 12.2 | 1.20 | 0.8 | 11.9 | 2.9 (29%) | 13 |
| 11 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 1 | 37 | 8.9 | **4.16** | 10.2 | 1.14 | 0.7 | 9.9 | 3.0 (34%) | 13 |
| 11 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 2 | 40 | 8.5 | **4.73** | 9.9 | 1.16 | 0.8 | 9.6 | 2.4 (29%) | 13 |
| 11 | `hybrid --pin --no-expert-prefetch --ubatch 2048` | 3 | 66 | 10.1 | **6.53** | 12.1 | 1.20 | 0.8 | 11.8 | 2.7 (27%) | 13 |
| 12 | `hybrid --pin --no-expert-prefetch --offload-core` | 1 | 37 | 8.7 | **4.25** | 10.2 | 1.18 | 0.6 | 9.9 | 2.2 (26%) | 13 |
| 12 | `hybrid --pin --no-expert-prefetch --offload-core` | 2 | 40 | 8.4 | **4.77** | 9.8 | 1.17 | 0.6 | 9.6 | 2.3 (28%) | 13 |
| 12 | `hybrid --pin --no-expert-prefetch --offload-core` | 3 | 66 | 10.3 | **6.40** | 12.2 | 1.18 | 0.6 | 11.8 | 3.1 (30%) | 13 |
