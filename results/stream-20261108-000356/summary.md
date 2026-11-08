# stream-20261108-000356

date: 2026-11-08 00:03:56 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ecores 4 hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 hybrid --pin --no-expert-prefetch --ecores 4 hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 9d7fa5fc8 0 local changes)
power: 'Battery Power'
swap: total = 7168.00M  used = 6517.69M  free = 650.31M  (encrypted)
memory: System-wide memory free percentage: 70%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 36% of a core > 30% (launchd 19, mds_stores 7, 2.1.319 5, Activity Monitor 3, Wispr Flow 2)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **3.71** | 5.12 | 144 | 21899 | 41.0 | 12.0 | 1206 | 6518 | 0 | 2.9 | 8.3 | 13.1 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4` | **3.31** | 5.07 | 144 | 24026 | 41.1 | 12.0 | 1226 | 6406 | 0 | 4.3 | 8.5 | 12.9 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **3.82** | 4.51 | 144 | 21249 | 41.7 | 14.3 | 1205 | 6198 | 16352 | 6.1 | 10.4 | 13.2 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4` | **3.34** | 4.87 | 144 | 22260 | 41.0 | 12.9 | 1160 | 6013 | 35538 | 4.1 | 9.0 | 12.9 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **2.96** | 4.28 | 144 | 22207 | 41.7 | 14.1 | 1133 | 4245 | 0 | 6.6 | 11.1 | 13.4 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.9 | **4.18** | 10.2 | 1.15 | 0.8 | 9.9 | 2.9 (33%) | 22 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.6 | **4.67** | 9.9 | 1.16 | 0.8 | 9.6 | 2.5 (29%) | 22 |
| 1 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.5 | **6.27** | 12.1 | 1.15 | 0.8 | 11.8 | 3.5 (33%) | 22 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4` | 1 | 37 | 9.1 | **4.07** | 10.2 | 1.13 | 0.9 | 9.9 | 2.9 (32%) | 21 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4` | 2 | 40 | 8.6 | **4.64** | 9.9 | 1.15 | 0.9 | 9.7 | 2.8 (32%) | 21 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4` | 3 | 66 | 10.5 | **6.29** | 12.3 | 1.17 | 0.9 | 12.0 | 3.4 (33%) | 21 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 37 | 9.8 | **3.76** | 10.5 | 1.06 | 0.6 | 10.2 | 3.2 (33%) | 9 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 40 | 9.7 | **4.11** | 10.1 | 1.03 | 0.6 | 9.8 | 3.3 (34%) | 9 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 3 | 66 | 12.1 | **5.45** | 12.4 | 1.03 | 0.6 | 12.1 | 4.1 (33%) | 9 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4` | 1 | 37 | 9.3 | **3.96** | 10.2 | 1.09 | 0.9 | 9.9 | 2.9 (31%) | 9 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4` | 2 | 40 | 8.8 | **4.52** | 9.9 | 1.12 | 0.9 | 9.6 | 3.1 (36%) | 9 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4` | 3 | 66 | 11.2 | **5.90** | 12.3 | 1.10 | 0.9 | 12.0 | 3.8 (34%) | 9 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 37 | 10.1 | **3.67** | 10.4 | 1.03 | 0.6 | 10.2 | 3.3 (33%) | 20 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 40 | 10.9 | **3.68** | 10.1 | 0.93 | 0.7 | 9.8 | 3.6 (33%) | 20 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 3 | 66 | 12.4 | **5.31** | 12.5 | 1.00 | 0.6 | 12.1 | 3.9 (32%) | 20 |
