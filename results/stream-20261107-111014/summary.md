# stream-20261107-111014

date: 2026-11-07 11:10:14 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 2 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 2
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork c68618a25 1 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1767.06M  free = 1304.94M  (encrypted)
memory: System-wide memory free percentage: 76%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **3.93** | 4.51 | 64 | 19643 | 29.0 | 7.0 | 1203 | 1767 | 0 | 1.4 | 7.9 | 13.5 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 2` | **4.00** | 4.63 | 64 | 21565 | 28.7 | 6.2 | 1231 | 1767 | 0 | 1.1 | 7.8 | 13.5 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **3.87** | 4.58 | 64 | 19611 | 28.6 | 6.3 | 1178 | 1767 | 0 | 1.4 | 7.9 | 13.5 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 2` | **3.60** | 4.52 | 64 | 21369 | 28.7 | 6.5 | 1168 | 1767 | 0 | 1.4 | 7.9 | 13.5 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 8.8 | **4.20** | 10.2 | 1.16 | 1.1 | 9.9 | 2.3 (26%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 8.3 | **4.84** | 9.8 | 1.19 | 1.2 | 9.5 | 1.9 (22%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 2` | 1 | 37 | 8.4 | **4.38** | 10.2 | 1.20 | 1.2 | 9.9 | 2.0 (24%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 2` | 2 | 40 | 8.2 | **4.90** | 9.8 | 1.20 | 1.2 | 9.6 | 1.9 (23%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 8.6 | **4.31** | 10.2 | 1.18 | 1.1 | 9.8 | 2.0 (23%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 8.2 | **4.87** | 9.8 | 1.19 | 1.2 | 9.5 | 2.1 (26%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 2` | 1 | 37 | 8.6 | **4.28** | 10.2 | 1.18 | 1.2 | 9.9 | 2.0 (23%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 2` | 2 | 40 | 8.4 | **4.77** | 9.9 | 1.18 | 1.2 | 9.6 | 1.9 (23%) | 13 |
