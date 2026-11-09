# stream-20261109-041209

date: 2026-11-09 04:12:09 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 8 0-2 -- hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork be18466f4 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1357.31M  free = 1714.69M  (encrypted)
memory: System-wide memory free percentage: 72%
prompts: data/prefill_prompts.txt 0-2, 8 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **3.93** | 33.89 | 24 | 23683 | 84.5 | 21.4 | 1019 | 1357 | 0 | 2.4 | 10.5 | 13.9 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 0 | 127 | 11.8 | **10.76** | 14.2 | 1.20 | 0.6 | 13.8 | 2.9 (25%) | 76 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 512 | 27.0 | **18.95** | 30.1 | 1.11 | 0.6 | 28.9 | 6.9 (26%) | 76 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 2048 | 40.5 | **50.60** | 35.7 | 0.88 | 0.7 | 33.7 | 9.3 (23%) | 76 |
