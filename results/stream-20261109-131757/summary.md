# stream-20261109-131757

date: 2026-11-09 13:17:57 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 7d4acd7c8 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2169.56M  free = 902.44M  (encrypted)
memory: System-wide memory free percentage: 77%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **4.59** | 5.12 | 144 | 17113 | 41.3 | 10.7 | 1201 | 2170 | 0 | 1.6 | 10.2 | 14.6 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 37 | 8.9 | **4.14** | 10.4 | 1.16 | 0.6 | 10.1 | 2.6 (29%) | 3 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 40 | 8.7 | **4.61** | 9.9 | 1.14 | 0.6 | 9.7 | 2.6 (30%) | 3 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 3 | 66 | 10.3 | **6.39** | 12.3 | 1.19 | 0.6 | 12.0 | 2.9 (28%) | 3 |
