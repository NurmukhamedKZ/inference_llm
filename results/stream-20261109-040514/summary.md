# stream-20261109-040514

date: 2026-11-09 04:05:14 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 8 0-2 -- hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 9d7fa5fc8 4 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1357.31M  free = 1714.69M  (encrypted)
memory: System-wide memory free percentage: 74%
prompts: data/prefill_prompts.txt 0-2, 8 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **4.26** | 35.00 | 24 | 23449 | 84.5 | 21.8 | 1039 | 1357 | 0 | 2.3 | 10.3 | 14.1 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 0 | 127 | 12.2 | **10.39** | 14.1 | 1.16 | 0.6 | 13.7 | 3.2 (26%) | 80 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 512 | 25.1 | **20.41** | 29.5 | 1.18 | 0.6 | 28.9 | 6.8 (27%) | 80 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 2048 | 39.5 | **51.89** | 35.3 | 0.89 | 0.7 | 33.8 | 9.3 (24%) | 80 |
