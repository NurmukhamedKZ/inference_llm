# stream-20261107-111403

date: 2026-11-07 11:14:03 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-no-mmid hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-no-mmid
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork c68618a25 1 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1767.06M  free = 1304.94M  (encrypted)
memory: System-wide memory free percentage: 74%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **3.97** | 4.62 | 64 | 19897 | 28.9 | 7.1 | 1240 | 1767 | 0 | 1.4 | 7.8 | 13.4 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | **3.58** | 4.58 | 64 | 21162 | 28.7 | 6.1 | 1173 | 1767 | 0 | 1.5 | 7.9 | 13.5 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-no-mmid` | **4.07** | 4.61 | 64 | 19841 | 28.7 | 6.3 | 1226 | 1767 | 0 | 1.2 | 7.8 | 13.5 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **4.06** | 4.72 | 64 | 19850 | 28.7 | 5.6 | 1251 | 1767 | 0 | 1.1 | 7.9 | 13.5 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | **3.70** | 4.58 | 64 | 20770 | 28.6 | 6.3 | 1173 | 1767 | 0 | 1.4 | 7.8 | 13.5 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-no-mmid` | **3.99** | 4.51 | 64 | 20090 | 28.7 | 6.4 | 1198 | 1767 | 0 | 1.5 | 7.9 | 13.6 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 8.5 | **4.35** | 10.2 | 1.20 | 1.1 | 9.9 | 2.4 (28%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 8.1 | **4.91** | 9.8 | 1.21 | 1.2 | 9.6 | 2.2 (27%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | 1 | 37 | 8.6 | **4.31** | 10.2 | 1.19 | 1.2 | 9.9 | 2.0 (23%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | 2 | 40 | 8.2 | **4.87** | 9.8 | 1.20 | 1.2 | 9.6 | 1.7 (21%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-no-mmid` | 1 | 37 | 8.5 | **4.36** | 10.2 | 1.20 | 1.2 | 9.9 | 2.0 (23%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-no-mmid` | 2 | 40 | 8.2 | **4.87** | 9.8 | 1.20 | 1.3 | 9.6 | 1.8 (22%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 8.2 | **4.48** | 10.2 | 1.23 | 1.2 | 9.9 | 1.6 (20%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 8.1 | **4.96** | 9.8 | 1.22 | 1.2 | 9.6 | 1.8 (22%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | 1 | 37 | 8.6 | **4.29** | 10.1 | 1.18 | 1.2 | 9.9 | 2.2 (26%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | 2 | 40 | 8.2 | **4.90** | 9.8 | 1.20 | 1.2 | 9.5 | 1.9 (23%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-no-mmid` | 1 | 37 | 8.9 | **4.14** | 10.2 | 1.14 | 1.2 | 9.9 | 2.2 (25%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-no-mmid` | 2 | 40 | 8.1 | **4.92** | 9.8 | 1.21 | 1.3 | 9.6 | 1.9 (24%) | 13 |
