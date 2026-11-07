# stream-20261107-114524

date: 2026-11-07 11:45:24 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 6 --ecores-mmid hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 6 --ecores-mmid
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork c68618a25 1 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1976.06M  free = 1095.94M  (encrypted)
memory: System-wide memory free percentage: 75%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **3.96** | 4.63 | 64 | 18816 | 29.0 | 7.1 | 1201 | 1976 | 0 | 1.5 | 7.6 | 13.6 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | **4.14** | 4.62 | 64 | 18570 | 28.5 | 6.0 | 1236 | 1976 | 0 | 1.5 | 7.7 | 13.9 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 6 --ecores-mmid` | **3.52** | 4.55 | 64 | 20051 | 28.5 | 6.5 | 1165 | 1976 | 0 | 1.3 | 7.6 | 13.9 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **3.75** | 4.63 | 64 | 18450 | 28.4 | 6.0 | 1191 | 1976 | 0 | 1.5 | 7.6 | 13.9 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | **3.68** | 4.59 | 64 | 18485 | 28.4 | 6.0 | 1161 | 1976 | 0 | 1.5 | 7.6 | 13.9 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 6 --ecores-mmid` | **2.81** | 4.57 | 64 | 20377 | 28.4 | 6.1 | 1087 | 1976 | 0 | 1.6 | 8.1 | 13.9 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 8.6 | **4.31** | 10.2 | 1.19 | 1.1 | 9.9 | 2.5 (30%) | 4 |
| 1 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 8.0 | **4.97** | 9.8 | 1.21 | 1.2 | 9.5 | 1.8 (22%) | 4 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | 1 | 37 | 8.2 | **4.49** | 10.1 | 1.23 | 1.2 | 9.8 | 1.7 (20%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | 2 | 40 | 8.4 | **4.75** | 9.8 | 1.16 | 1.3 | 9.5 | 2.0 (23%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 6 --ecores-mmid` | 1 | 37 | 8.7 | **4.24** | 10.1 | 1.16 | 1.3 | 9.8 | 2.6 (29%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 6 --ecores-mmid` | 2 | 40 | 8.2 | **4.89** | 9.8 | 1.19 | 1.4 | 9.5 | 1.7 (21%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 8.5 | **4.35** | 10.1 | 1.19 | 1.1 | 9.8 | 1.9 (22%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 8.1 | **4.93** | 9.7 | 1.20 | 1.2 | 9.5 | 1.7 (21%) | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | 1 | 37 | 8.5 | **4.37** | 10.1 | 1.19 | 1.2 | 9.8 | 1.8 (21%) | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | 2 | 40 | 8.3 | **4.82** | 9.7 | 1.17 | 1.3 | 9.5 | 2.1 (25%) | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 6 --ecores-mmid` | 1 | 37 | 8.6 | **4.31** | 10.1 | 1.18 | 1.3 | 9.8 | 2.0 (23%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 6 --ecores-mmid` | 2 | 40 | 8.3 | **4.84** | 9.7 | 1.18 | 1.3 | 9.5 | 1.9 (23%) | 13 |
