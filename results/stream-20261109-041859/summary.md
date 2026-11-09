# stream-20261109-041859

date: 2026-11-09 04:18:59 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork be18466f4 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1357.31M  free = 1714.69M  (encrypted)
memory: System-wide memory free percentage: 73%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **4.05** | 4.91 | 144 | 18541 | 41.5 | 10.1 | 1163 | 1357 | 0 | 1.8 | 10.3 | 14.0 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 37 | 8.8 | **4.21** | 10.4 | 1.19 | 0.6 | 10.1 | 2.0 (23%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 40 | 9.3 | **4.31** | 10.0 | 1.08 | 0.6 | 9.7 | 2.4 (26%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 3 | 66 | 11.0 | **5.98** | 12.4 | 1.13 | 0.6 | 12.1 | 2.8 (26%) | 13 |
