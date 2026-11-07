# stream-20261107-121700

date: 2026-11-07 12:17:00 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view hybrid --pin --no-expert-prefetch --tpool 50 hybrid --pin --no-expert-prefetch --tpool 0 hybrid --pin --no-expert-prefetch --bf16-neon hybrid --pin --no-expert-prefetch --bf16-neon hybrid --pin --no-expert-prefetch --tpool 0 hybrid --pin --no-expert-prefetch --tpool 50 hybrid --pin --no-expert-prefetch --rs-view hybrid --pin --no-expert-prefetch
lock: waited 500 s, held by: pid 13536, since 2026-11-07 12:08:17, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 8 1-2 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --offload-core hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512 hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork c68618a25 0 local changes)
power: 'AC Power'
swap: total = 4096.00M  used = 2680.81M  free = 1415.19M  (encrypted)
memory: System-wide memory free percentage: 74%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 61% of a core > 30% (cmux 25, 2.1.319 23, Finder 6, caveman-proxy 4, airportd 3)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **3.98** | 5.35 | 144 | 18676 | 40.2 | 9.3 | 1187 | 2681 | 0 | 1.6 | 7.7 | 13.9 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view` | **3.87** | 5.35 | 144 | 18086 | 40.4 | 9.1 | 1186 | 2673 | 0 | 2.2 | 7.7 | 13.9 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --tpool 50` | **3.59** | 5.06 | 144 | 18870 | 40.6 | 10.3 | 1112 | 2673 | 0 | 2.1 | 8.1 | 13.9 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --tpool 0` | **3.87** | 5.38 | 144 | 19189 | 40.6 | 8.7 | 1211 | 2673 | 0 | 1.6 | 7.9 | 13.6 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --bf16-neon` | **3.97** | 5.28 | 144 | 19165 | 40.6 | 9.7 | 1188 | 2673 | 0 | 1.6 | 7.9 | 13.6 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --bf16-neon` | **3.92** | 5.37 | 144 | 19183 | 40.5 | 9.1 | 1202 | 2673 | 0 | 1.7 | 8.0 | 13.7 | – | 0 |
| 7 | `hybrid --pin --no-expert-prefetch --tpool 0` | **3.77** | 5.27 | 144 | 19287 | 40.5 | 9.3 | 1183 | 2673 | 0 | 2.0 | 7.9 | 13.6 | – | 0 |
| 8 | `hybrid --pin --no-expert-prefetch --tpool 50` | **3.70** | 5.22 | 144 | 18908 | 40.6 | 9.8 | 1160 | 2673 | 0 | 1.6 | 7.9 | 13.6 | – | 0 |
| 9 | `hybrid --pin --no-expert-prefetch --rs-view` | **3.68** | 5.33 | 144 | 18530 | 40.5 | 9.9 | 1110 | 2673 | 0 | 2.4 | 7.8 | 13.6 | – | 0 |
| 10 | `hybrid --pin --no-expert-prefetch` | **3.86** | 5.32 | 144 | 19316 | 40.5 | 9.0 | 1168 | 2673 | 0 | 1.4 | 7.9 | 13.6 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.4 | **4.38** | 10.1 | 1.20 | 0.8 | 9.8 | 2.1 (25%) | 0 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.1 | **4.91** | 9.7 | 1.20 | 0.8 | 9.5 | 2.2 (27%) | 0 |
| 1 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.1 | **6.52** | 12.0 | 1.19 | 0.8 | 11.7 | 2.5 (25%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view` | 1 | 37 | 8.3 | **4.44** | 10.1 | 1.22 | 0.8 | 9.8 | 1.7 (21%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view` | 2 | 40 | 8.2 | **4.87** | 9.7 | 1.18 | 0.8 | 9.5 | 2.5 (30%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view` | 3 | 66 | 10.2 | **6.49** | 12.0 | 1.18 | 0.8 | 11.7 | 2.5 (25%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --tpool 50` | 1 | 37 | 8.8 | **4.23** | 10.1 | 1.16 | 1.1 | 9.8 | 2.3 (26%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --tpool 50` | 2 | 40 | 9.3 | **4.31** | 9.9 | 1.06 | 1.1 | 9.6 | 2.7 (30%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --tpool 50` | 3 | 66 | 10.2 | **6.45** | 12.1 | 1.18 | 1.1 | 11.7 | 2.6 (25%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --tpool 0` | 1 | 37 | 8.5 | **4.37** | 10.2 | 1.20 | 0.8 | 9.9 | 1.9 (23%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --tpool 0` | 2 | 40 | 8.1 | **4.95** | 9.8 | 1.22 | 0.8 | 9.6 | 1.9 (24%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --tpool 0` | 3 | 66 | 10.0 | **6.59** | 12.1 | 1.21 | 0.8 | 11.7 | 2.4 (24%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 1 | 37 | 8.8 | **4.21** | 10.2 | 1.16 | 0.8 | 9.9 | 2.3 (27%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 2 | 40 | 8.5 | **4.71** | 9.8 | 1.15 | 0.8 | 9.5 | 2.4 (28%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 3 | 66 | 9.8 | **6.72** | 12.1 | 1.23 | 0.8 | 11.7 | 2.3 (24%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 1 | 37 | 8.4 | **4.43** | 10.2 | 1.21 | 0.8 | 9.9 | 2.0 (24%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 2 | 40 | 8.2 | **4.88** | 9.8 | 1.19 | 0.8 | 9.5 | 1.8 (22%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 3 | 66 | 10.1 | **6.55** | 12.1 | 1.20 | 0.8 | 11.7 | 2.6 (26%) | 13 |
| 7 | `hybrid --pin --no-expert-prefetch --tpool 0` | 1 | 37 | 8.6 | **4.33** | 10.2 | 1.19 | 0.8 | 9.9 | 1.7 (20%) | 13 |
| 7 | `hybrid --pin --no-expert-prefetch --tpool 0` | 2 | 40 | 8.5 | **4.72** | 9.8 | 1.16 | 0.8 | 9.6 | 2.4 (28%) | 13 |
| 7 | `hybrid --pin --no-expert-prefetch --tpool 0` | 3 | 66 | 10.1 | **6.53** | 12.1 | 1.19 | 0.8 | 11.7 | 2.5 (25%) | 13 |
| 8 | `hybrid --pin --no-expert-prefetch --tpool 50` | 1 | 37 | 8.7 | **4.24** | 10.1 | 1.16 | 1.1 | 9.9 | 2.2 (25%) | 13 |
| 8 | `hybrid --pin --no-expert-prefetch --tpool 50` | 2 | 40 | 8.4 | **4.75** | 9.8 | 1.17 | 1.2 | 9.6 | 2.2 (27%) | 13 |
| 8 | `hybrid --pin --no-expert-prefetch --tpool 50` | 3 | 66 | 10.3 | **6.44** | 12.1 | 1.18 | 1.1 | 11.7 | 2.7 (26%) | 13 |
| 9 | `hybrid --pin --no-expert-prefetch --rs-view` | 1 | 37 | 8.4 | **4.40** | 10.1 | 1.21 | 0.8 | 9.8 | 1.9 (23%) | 13 |
| 9 | `hybrid --pin --no-expert-prefetch --rs-view` | 2 | 40 | 8.3 | **4.82** | 9.8 | 1.18 | 0.8 | 9.5 | 2.3 (27%) | 13 |
| 9 | `hybrid --pin --no-expert-prefetch --rs-view` | 3 | 66 | 10.1 | **6.51** | 12.1 | 1.19 | 0.8 | 11.7 | 2.7 (27%) | 13 |
| 10 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.5 | **4.35** | 10.2 | 1.19 | 0.8 | 9.8 | 1.9 (23%) | 13 |
| 10 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.3 | **4.80** | 9.8 | 1.18 | 0.8 | 9.5 | 2.5 (30%) | 13 |
| 10 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.0 | **6.57** | 12.1 | 1.20 | 0.8 | 11.7 | 2.4 (23%) | 13 |
