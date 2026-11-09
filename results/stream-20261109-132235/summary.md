# stream-20261109-132235

date: 2026-11-09 13:22:35 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- none --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 7d4acd7c8 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2161.56M  free = 910.44M  (encrypted)
memory: System-wide memory free percentage: 79%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `none --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **0.88** | 1.34 | 144 | 19244 | 0.0 | 0.0 | 370 | 2162 | 0 | 4.5 | 10.3 | 14.2 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `none --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 37 | 27.7 | **1.33** | 11.1 | 0.40 | 0.2 | 0.0 | 0.0 (0%) | 3 |
| 1 | `none --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 40 | 44.9 | **0.89** | 10.8 | 0.24 | 0.2 | 0.0 | 0.0 (0%) | 3 |
| 1 | `none --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 3 | 66 | 33.7 | **1.96** | 13.0 | 0.39 | 0.2 | 0.0 | 0.0 (0%) | 3 |
