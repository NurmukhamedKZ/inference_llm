# stream-20261106-223046

date: 2026-11-06 22:30:46 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --tpool 50 observe --pin --fixed --no-expert-prefetch observe --pin --fixed --no-expert-prefetch --tpool 50 hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --tpool 50
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork d01aab268 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2010.44M  free = 1061.56M  (encrypted)
memory: System-wide memory free percentage: 77%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 260% of a core > 30% (mediaanalysisd 142, speechmaintenanc 44, mds_stores 21, opendirectoryd 18, launchd 13, lsd 11, runningboardd 10)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **4.12** | 4.58 | 64 | 19651 | 28.9 | 8.3 | 1245 | 2002 | 0 | 1.1 | 7.5 | 13.8 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --tpool 50` | **4.09** | 4.33 | 64 | 20888 | 29.0 | 8.8 | 1219 | 1994 | 0 | 2.2 | 7.8 | 13.2 | – | 0 |
| 3 | `observe --pin --fixed --no-expert-prefetch` | **6.86** | 24.96 | 64 | 3 | 0.0 | 0.0 | 18 | 1970 | 0 | 0.1 | 7.5 | 10.4 | – | 0 |
| 4 | `observe --pin --fixed --no-expert-prefetch --tpool 50` | **6.59** | 18.72 | 64 | 0 | 0.0 | 0.0 | 3 | 1970 | 0 | 0.0 | 7.5 | 10.3 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch` | **4.13** | 4.69 | 64 | 19665 | 28.9 | 7.5 | 1233 | 1970 | 0 | 0.9 | 7.6 | 13.7 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --tpool 50` | **3.74** | 4.48 | 64 | 19755 | 28.6 | 7.0 | 1184 | 1970 | 0 | 1.1 | 7.5 | 13.8 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.6 | **4.31** | 10.1 | 1.18 | 0.8 | 9.8 | 2.6 (30%) | 4 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.2 | **4.87** | 9.7 | 1.18 | 0.8 | 9.5 | 2.5 (30%) | 4 |
| 2 | `hybrid --pin --no-expert-prefetch --tpool 50` | 1 | 37 | 9.4 | **3.93** | 10.3 | 1.09 | 1.2 | 10.0 | 3.2 (34%) | 11 |
| 2 | `hybrid --pin --no-expert-prefetch --tpool 50` | 2 | 40 | 8.4 | **4.78** | 9.8 | 1.17 | 1.2 | 9.6 | 2.6 (31%) | 11 |
| 3 | `observe --pin --fixed --no-expert-prefetch` | 1 | 37 | 1.6 | **23.39** | 0.0 | 0.01 | 1.4 | 0.0 | 0.0 (0%) | 0 |
| 3 | `observe --pin --fixed --no-expert-prefetch` | 2 | 40 | 1.5 | **26.61** | 0.0 | 0.00 | 1.6 | 0.0 | 0.0 (0%) | 0 |
| 4 | `observe --pin --fixed --no-expert-prefetch --tpool 50` | 1 | 37 | 2.1 | **17.90** | 0.0 | 0.00 | 3.3 | 0.0 | 0.0 (0%) | 0 |
| 4 | `observe --pin --fixed --no-expert-prefetch --tpool 50` | 2 | 40 | 2.0 | **19.55** | 0.0 | 0.00 | 3.4 | 0.0 | 0.0 (0%) | 0 |
| 5 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.3 | **4.45** | 10.1 | 1.22 | 0.8 | 9.9 | 2.4 (29%) | 0 |
| 5 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.1 | **4.93** | 9.8 | 1.21 | 0.8 | 9.6 | 2.3 (29%) | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --tpool 50` | 1 | 37 | 8.9 | **4.18** | 10.1 | 1.14 | 1.1 | 9.8 | 2.6 (29%) | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --tpool 50` | 2 | 40 | 8.3 | **4.80** | 9.8 | 1.17 | 1.2 | 9.5 | 2.3 (28%) | 0 |
