# stream-20261107-125544

date: 2026-11-07 12:55:44 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512 hybrid --pin --no-expert-prefetch --offload-core hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 7 s, held by: pid 61503, since 2026-11-07 12:55:03, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork c68618a25 0 local changes)
power: 'AC Power'
swap: total = 4096.00M  used = 2584.81M  free = 1511.19M  (encrypted)
memory: System-wide memory free percentage: 59%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 36% of a core > 30% (cmux 14, 2.1.319 10, 2.1.319 5, Finder 4, 2.1.319 3)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **3.91** | 4.44 | 64 | 21198 | 29.0 | 8.7 | 1206 | 2585 | 0 | 1.6 | 7.8 | 13.1 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | **4.28** | 4.01 | 64 | 19507 | 29.4 | 9.6 | 1212 | 2561 | 0 | 2.2 | 10.2 | 13.7 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --offload-core` | **3.57** | 4.26 | 64 | 22172 | 29.2 | 8.8 | 1166 | 2553 | 0 | 2.2 | 9.5 | 12.2 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | **4.25** | 4.80 | 64 | 19195 | 28.6 | 7.1 | 1261 | 2553 | 0 | 0.9 | 7.6 | 13.8 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | **4.47** | 4.21 | 64 | 18384 | 29.4 | 8.9 | 1222 | 2553 | 0 | 1.4 | 10.1 | 14.0 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.8 | **4.19** | 10.2 | 1.15 | 0.8 | 9.9 | 2.7 (30%) | 5 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.5 | **4.70** | 9.9 | 1.16 | 0.8 | 9.6 | 2.6 (30%) | 5 |
| 2 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 37 | 9.9 | **3.75** | 10.4 | 1.06 | 0.6 | 10.1 | 3.3 (33%) | 3 |
| 2 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 40 | 9.3 | **4.29** | 10.0 | 1.07 | 0.6 | 9.7 | 2.8 (30%) | 3 |
| 3 | `hybrid --pin --no-expert-prefetch --offload-core` | 1 | 37 | 9.2 | **4.03** | 10.3 | 1.12 | 0.6 | 10.0 | 2.8 (31%) | 3 |
| 3 | `hybrid --pin --no-expert-prefetch --offload-core` | 2 | 40 | 8.9 | **4.50** | 9.9 | 1.12 | 0.5 | 9.7 | 2.8 (31%) | 3 |
| 4 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.3 | **4.48** | 10.1 | 1.22 | 0.8 | 9.8 | 2.3 (28%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 7.8 | **5.13** | 9.7 | 1.25 | 0.8 | 9.5 | 2.2 (28%) | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 37 | 9.1 | **4.07** | 10.4 | 1.14 | 0.6 | 10.1 | 2.8 (31%) | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 40 | 9.2 | **4.36** | 10.0 | 1.09 | 0.6 | 9.7 | 2.7 (30%) | 0 |
