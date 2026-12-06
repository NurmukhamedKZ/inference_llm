# stream-20261206-113419

date: 2026-12-06 11:34:19 +0500
command: ./bench_stream.sh models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf 32 1-2 -- none none --gpu hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 917435371 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2682.88M  free = 389.12M  (encrypted)
memory: System-wide memory free percentage: 68%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 147% of a core > 30% (Telegram 56, 2.1.337 43, cmux 41, 2.1.337 5, CursorUIViewServ 2)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `none` | **2.98** | 2.67 | 64 | 8621 | 0.0 | 0.0 | 412 | 2683 | 0 | 2.0 | 3.3 | 6.8 | – | 0 |
| 2 | `none --gpu` | **2.44** | 2.63 | 64 | 10364 | 0.0 | 0.0 | 391 | 2667 | 0 | 3.3 | 7.9 | 6.7 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch` | **6.27** | 9.21 | 64 | 8139 | 18.0 | 5.2 | 1071 | 2579 | 0 | 1.4 | 6.0 | 9.0 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **7.54** | 8.14 | 64 | 7699 | 19.5 | 5.7 | 1094 | 2571 | 0 | 1.5 | 8.1 | 9.1 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `none` | 1 | 48 | 18.6 | **2.59** | 7.6 | 0.41 | 0.2 | 0.0 | 0.0 (0%) | 10 |
| 1 | `none` | 2 | 51 | 18.5 | **2.76** | 7.6 | 0.41 | 0.2 | 0.0 | 0.0 (0%) | 10 |
| 2 | `none --gpu` | 1 | 48 | 18.5 | **2.59** | 6.8 | 0.37 | 0.2 | 0.0 | 0.0 (0%) | 34 |
| 2 | `none --gpu` | 2 | 51 | 19.1 | **2.67** | 6.8 | 0.35 | 0.2 | 0.0 | 0.0 (0%) | 34 |
| 3 | `hybrid --pin --no-expert-prefetch` | 1 | 48 | 5.5 | **8.68** | 5.9 | 1.08 | 0.8 | 5.8 | 1.8 (33%) | 43 |
| 3 | `hybrid --pin --no-expert-prefetch` | 2 | 51 | 5.2 | **9.78** | 6.2 | 1.19 | 0.8 | 6.1 | 1.7 (33%) | 43 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 48 | 6.2 | **7.73** | 6.6 | 1.06 | 0.7 | 6.5 | 2.0 (32%) | 54 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 51 | 5.9 | **8.58** | 6.6 | 1.11 | 0.7 | 6.5 | 1.8 (30%) | 54 |
