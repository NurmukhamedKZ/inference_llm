# stream-20261107-125935

date: 2026-11-07 12:59:35 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ecores 4 hybrid --pin --no-expert-prefetch --ecores 4 hybrid --pin --no-expert-prefetch
lock: waited 213 s, held by: pid 62927, since 2026-11-07 12:55:44, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512 hybrid --pin --no-expert-prefetch --offload-core hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork f06de55d2 0 local changes)
power: 'AC Power'
swap: total = 4096.00M  used = 2552.81M  free = 1543.19M  (encrypted)
memory: System-wide memory free percentage: 73%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **4.37** | 5.58 | 144 | 18170 | 40.1 | 9.4 | 1245 | 2553 | 0 | 1.3 | 7.6 | 14.1 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4` | **4.50** | 5.43 | 144 | 18380 | 40.4 | 10.6 | 1253 | 2553 | 0 | 1.7 | 7.7 | 14.0 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4` | **4.34** | 5.52 | 144 | 18509 | 40.4 | 10.5 | 1247 | 2553 | 0 | 1.8 | 7.7 | 13.8 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | **4.17** | 5.39 | 144 | 18308 | 40.4 | 9.2 | 1216 | 2553 | 0 | 1.9 | 7.6 | 13.9 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.2 | **4.52** | 10.1 | 1.23 | 0.8 | 9.8 | 2.1 (26%) | 0 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 7.8 | **5.16** | 9.7 | 1.25 | 0.8 | 9.5 | 2.0 (25%) | 0 |
| 1 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 9.7 | **6.82** | 11.9 | 1.23 | 0.8 | 11.7 | 3.0 (31%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4` | 1 | 37 | 8.3 | **4.44** | 10.1 | 1.21 | 0.8 | 9.8 | 2.4 (29%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4` | 2 | 40 | 8.0 | **4.99** | 9.7 | 1.21 | 0.9 | 9.5 | 2.5 (31%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4` | 3 | 66 | 10.0 | **6.62** | 11.9 | 1.20 | 0.9 | 11.7 | 3.2 (32%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4` | 1 | 37 | 8.1 | **4.56** | 10.1 | 1.24 | 0.8 | 9.8 | 2.3 (28%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4` | 2 | 40 | 7.9 | **5.08** | 9.8 | 1.24 | 0.9 | 9.5 | 2.1 (27%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4` | 3 | 66 | 9.9 | **6.67** | 11.9 | 1.21 | 0.9 | 11.6 | 3.0 (31%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.6 | **4.33** | 10.1 | 1.19 | 0.8 | 9.8 | 2.2 (26%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 7.8 | **5.11** | 9.8 | 1.25 | 0.8 | 9.5 | 2.0 (25%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.1 | **6.51** | 12.0 | 1.19 | 0.8 | 11.7 | 2.2 (22%) | 0 |
