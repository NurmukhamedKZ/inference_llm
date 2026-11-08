# stream-20261109-025248

date: 2026-11-09 02:52:48 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch --ecores 4 hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ecores 4 hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 hybrid --pin --no-expert-prefetch
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 9d7fa5fc8 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1409.81M  free = 1662.19M  (encrypted)
memory: System-wide memory free percentage: 82%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 76% of a core > 30% (MenuBarAgent 26, cmux 17, NotificationCent 16, spotlightknowled 11, 2.1.319 7)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4` | **4.65** | 5.67 | 144 | 17202 | 40.4 | 9.9 | 1264 | 1410 | 0 | 1.3 | 7.8 | 14.3 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **4.83** | 5.14 | 144 | 16796 | 41.3 | 11.4 | 1235 | 1410 | 0 | 1.6 | 10.1 | 14.6 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch` | **4.37** | 5.76 | 144 | 16480 | 40.0 | 8.8 | 1199 | 1410 | 0 | 1.4 | 7.7 | 14.6 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4` | **4.55** | 5.65 | 144 | 16483 | 39.9 | 9.4 | 1241 | 1410 | 0 | 1.3 | 7.7 | 14.5 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **4.61** | 5.07 | 144 | 16523 | 41.2 | 10.6 | 1177 | 1402 | 0 | 1.5 | 10.1 | 14.8 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch` | **4.30** | 5.60 | 144 | 16495 | 39.9 | 7.8 | 1187 | 1402 | 0 | 1.2 | 7.6 | 14.7 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4` | 1 | 37 | 8.1 | **4.58** | 10.0 | 1.23 | 0.8 | 9.7 | 2.2 (27%) | 1 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4` | 2 | 40 | 7.7 | **5.17** | 9.7 | 1.25 | 0.9 | 9.5 | 2.0 (26%) | 1 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4` | 3 | 66 | 9.4 | **7.03** | 11.9 | 1.26 | 0.9 | 11.6 | 2.6 (27%) | 1 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 37 | 8.8 | **4.22** | 10.4 | 1.18 | 0.6 | 10.1 | 2.5 (29%) | 1 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 40 | 8.5 | **4.72** | 9.9 | 1.17 | 0.6 | 9.7 | 2.4 (28%) | 1 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 3 | 66 | 10.6 | **6.23** | 12.3 | 1.16 | 0.6 | 12.0 | 3.5 (33%) | 1 |
| 3 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 7.9 | **4.71** | 9.9 | 1.26 | 0.8 | 9.6 | 2.0 (26%) | 1 |
| 3 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 7.6 | **5.28** | 9.6 | 1.27 | 0.8 | 9.4 | 2.0 (26%) | 1 |
| 3 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 9.4 | **7.03** | 11.8 | 1.26 | 0.8 | 11.6 | 2.4 (26%) | 1 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4` | 1 | 37 | 7.8 | **4.74** | 9.9 | 1.27 | 0.9 | 9.6 | 2.0 (26%) | 1 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4` | 2 | 40 | 7.7 | **5.16** | 9.7 | 1.25 | 0.9 | 9.4 | 1.9 (24%) | 1 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4` | 3 | 66 | 9.8 | **6.76** | 11.8 | 1.21 | 0.9 | 11.6 | 3.0 (30%) | 1 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 37 | 8.8 | **4.19** | 10.3 | 1.17 | 0.6 | 10.0 | 2.3 (27%) | 1 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 40 | 8.8 | **4.56** | 9.9 | 1.13 | 0.6 | 9.6 | 2.7 (31%) | 1 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 3 | 66 | 10.6 | **6.21** | 12.3 | 1.16 | 0.6 | 12.0 | 2.8 (26%) | 1 |
| 6 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.1 | **4.58** | 9.9 | 1.23 | 0.8 | 9.6 | 1.6 (20%) | 1 |
| 6 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 7.9 | **5.08** | 9.7 | 1.23 | 0.8 | 9.4 | 1.6 (20%) | 1 |
| 6 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 9.6 | **6.89** | 11.8 | 1.24 | 0.8 | 11.6 | 2.6 (27%) | 1 |
