# stream-20261109-132025

date: 2026-11-09 13:20:25 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 7d4acd7c8 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2169.56M  free = 902.44M  (encrypted)
memory: System-wide memory free percentage: 76%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **3.72** | 5.08 | 144 | 18624 | 41.4 | 10.6 | 1200 | 2170 | 0 | 2.0 | 10.2 | 14.6 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 37 | 8.2 | **4.53** | 10.4 | 1.27 | 0.6 | 10.1 | 2.2 (27%) | 4 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 40 | 8.5 | **4.71** | 9.9 | 1.17 | 0.6 | 9.7 | 2.2 (26%) | 4 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 3 | 66 | 11.5 | **5.73** | 12.4 | 1.08 | 0.6 | 12.1 | 3.6 (32%) | 4 |
