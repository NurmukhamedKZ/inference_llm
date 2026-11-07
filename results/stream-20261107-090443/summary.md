# stream-20261107-090443

date: 2026-11-07 09:04:43 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view hybrid --pin --no-expert-prefetch --tpool 0 hybrid --pin --no-expert-prefetch --tpool 50 hybrid --pin --no-expert-prefetch --bf16-neon hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view hybrid --pin --no-expert-prefetch --tpool 0 hybrid --pin --no-expert-prefetch --tpool 50 hybrid --pin --no-expert-prefetch --bf16-neon
lock: waited 1068 s, held by: pid 44832, since 2026-11-07 06:56:53, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 664cb6500 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1788.88M  free = 1283.12M  (encrypted)
memory: System-wide memory free percentage: 73%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 31% of a core > 30% (cmux 14, 2.1.319 6, dasd 4, Activity Monitor 3, Finder 3)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **3.85** | 4.60 | 64 | 20505 | 28.7 | 7.4 | 1260 | 1789 | 0 | 1.0 | 7.7 | 13.8 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view` | **3.88** | 4.31 | 64 | 21898 | 29.0 | 9.4 | 1210 | 1789 | 0 | 1.6 | 7.7 | 12.8 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --tpool 0` | **3.94** | 4.53 | 64 | 21577 | 29.0 | 8.3 | 1260 | 1781 | 0 | 1.1 | 7.7 | 12.9 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --tpool 50` | **4.20** | 4.49 | 64 | 21001 | 28.8 | 7.4 | 1270 | 1781 | 0 | 0.7 | 7.8 | 13.2 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --bf16-neon` | **4.12** | 4.49 | 64 | 20830 | 29.0 | 8.1 | 1230 | 1781 | 0 | 1.2 | 7.8 | 13.1 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch` | **4.11** | 4.67 | 64 | 21064 | 28.9 | 7.4 | 1271 | 1781 | 0 | 0.8 | 7.7 | 13.1 | – | 0 |
| 7 | `hybrid --pin --no-expert-prefetch --rs-view` | **3.95** | 4.66 | 64 | 20971 | 28.8 | 7.2 | 1256 | 1781 | 0 | 1.1 | 7.6 | 13.2 | – | 0 |
| 8 | `hybrid --pin --no-expert-prefetch --tpool 0` | **3.99** | 4.44 | 64 | 21282 | 28.9 | 7.8 | 1274 | 1781 | 0 | 1.0 | 7.7 | 13.2 | – | 0 |
| 9 | `hybrid --pin --no-expert-prefetch --tpool 50` | **4.09** | 4.52 | 64 | 20446 | 28.8 | 7.1 | 1209 | 1781 | 0 | 1.2 | 7.7 | 13.2 | – | 0 |
| 10 | `hybrid --pin --no-expert-prefetch --bf16-neon` | **4.15** | 4.62 | 64 | 20392 | 28.9 | 7.9 | 1296 | 1781 | 0 | 1.1 | 7.7 | 13.3 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.4 | **4.38** | 10.1 | 1.20 | 0.8 | 9.8 | 2.3 (27%) | 3 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.3 | **4.83** | 9.7 | 1.17 | 0.8 | 9.5 | 2.7 (33%) | 3 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view` | 1 | 37 | 9.0 | **4.09** | 10.3 | 1.13 | 0.8 | 10.0 | 3.1 (34%) | 4 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view` | 2 | 40 | 8.8 | **4.54** | 9.9 | 1.12 | 0.8 | 9.7 | 3.0 (34%) | 4 |
| 3 | `hybrid --pin --no-expert-prefetch --tpool 0` | 1 | 37 | 8.7 | **4.23** | 10.2 | 1.17 | 0.8 | 9.9 | 2.6 (30%) | 4 |
| 3 | `hybrid --pin --no-expert-prefetch --tpool 0` | 2 | 40 | 8.3 | **4.84** | 9.9 | 1.20 | 0.8 | 9.6 | 2.6 (32%) | 4 |
| 4 | `hybrid --pin --no-expert-prefetch --tpool 50` | 1 | 37 | 8.7 | **4.26** | 10.2 | 1.17 | 1.1 | 9.9 | 2.5 (29%) | 3 |
| 4 | `hybrid --pin --no-expert-prefetch --tpool 50` | 2 | 40 | 8.5 | **4.73** | 9.8 | 1.16 | 1.1 | 9.6 | 2.5 (30%) | 3 |
| 5 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 1 | 37 | 8.8 | **4.20** | 10.2 | 1.16 | 0.8 | 9.9 | 2.8 (31%) | 3 |
| 5 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 2 | 40 | 8.3 | **4.79** | 9.9 | 1.19 | 0.8 | 9.7 | 2.7 (32%) | 3 |
| 6 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.4 | **4.41** | 10.2 | 1.21 | 0.8 | 9.9 | 2.4 (29%) | 3 |
| 6 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.1 | **4.93** | 9.8 | 1.21 | 0.8 | 9.6 | 2.2 (28%) | 3 |
| 7 | `hybrid --pin --no-expert-prefetch --rs-view` | 1 | 37 | 8.4 | **4.39** | 10.2 | 1.21 | 0.8 | 9.9 | 2.4 (29%) | 3 |
| 7 | `hybrid --pin --no-expert-prefetch --rs-view` | 2 | 40 | 8.1 | **4.92** | 9.8 | 1.21 | 0.8 | 9.6 | 2.3 (28%) | 3 |
| 8 | `hybrid --pin --no-expert-prefetch --tpool 0` | 1 | 37 | 8.7 | **4.26** | 10.2 | 1.17 | 0.8 | 9.9 | 2.6 (30%) | 3 |
| 8 | `hybrid --pin --no-expert-prefetch --tpool 0` | 2 | 40 | 8.6 | **4.63** | 9.8 | 1.14 | 0.8 | 9.6 | 2.7 (32%) | 3 |
| 9 | `hybrid --pin --no-expert-prefetch --tpool 50` | 1 | 37 | 8.6 | **4.29** | 10.2 | 1.18 | 1.2 | 9.9 | 2.3 (26%) | 3 |
| 9 | `hybrid --pin --no-expert-prefetch --tpool 50` | 2 | 40 | 8.4 | **4.76** | 9.8 | 1.17 | 1.2 | 9.6 | 2.4 (29%) | 3 |
| 10 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 1 | 37 | 8.5 | **4.37** | 10.2 | 1.20 | 0.8 | 9.9 | 2.7 (32%) | 1 |
| 10 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 2 | 40 | 8.2 | **4.87** | 9.9 | 1.20 | 0.8 | 9.6 | 2.5 (31%) | 1 |
