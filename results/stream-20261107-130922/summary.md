# stream-20261107-130922

date: 2026-11-07 13:09:22 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512 hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512 hybrid --pin --no-expert-prefetch
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork c68618a25 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1642.88M  free = 1429.12M  (encrypted)
memory: System-wide memory free percentage: 75%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | **4.27** | 4.04 | 64 | 19612 | 29.4 | 8.5 | 1228 | 1643 | 0 | 2.0 | 10.4 | 13.8 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch` | **4.22** | 4.57 | 64 | 19976 | 28.7 | 7.1 | 1273 | 1643 | 0 | 0.8 | 7.9 | 13.6 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | **4.37** | 4.14 | 64 | 19450 | 29.4 | 8.6 | 1146 | 1643 | 0 | 1.6 | 10.3 | 13.8 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | **3.72** | 4.55 | 64 | 19565 | 28.6 | 6.8 | 1227 | 1643 | 0 | 1.1 | 8.1 | 13.8 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 37 | 9.6 | **3.84** | 10.4 | 1.08 | 0.6 | 10.1 | 2.8 (29%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 40 | 9.4 | **4.25** | 10.0 | 1.06 | 0.6 | 9.8 | 2.6 (27%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.8 | **4.21** | 10.1 | 1.16 | 0.7 | 9.9 | 2.6 (30%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.1 | **4.96** | 9.8 | 1.21 | 0.8 | 9.5 | 2.3 (28%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 37 | 9.3 | **3.99** | 10.4 | 1.12 | 0.6 | 10.1 | 2.8 (30%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 40 | 9.3 | **4.29** | 10.0 | 1.08 | 0.6 | 9.7 | 2.8 (30%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.8 | **4.21** | 10.1 | 1.15 | 0.8 | 9.8 | 2.3 (26%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.1 | **4.93** | 9.7 | 1.20 | 0.8 | 9.5 | 2.2 (27%) | 13 |
