# stream-20261207-000725

date: 2026-12-07 00:07:25 +0500
command: ./bench_stream.sh models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf 48 1-3 -- none none --gpu none --offload-core hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 917435371 0 local changes)
power: 'AC Power'
swap: total = 7168.00M  used = 5891.19M  free = 1276.81M  (encrypted)
memory: System-wide memory free percentage: 45%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 89% of a core > 30% (WhatsApp 58, cameracaptured 23, com.apple.Virtua 8)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `none` | **1.26** | 2.53 | 144 | 21982 | 0.0 | 0.0 | 417 | 5891 | 0 | 9.8 | 5.0 | 4.5 | – | 0 |
| 2 | `none --gpu` | **1.67** | 2.83 | 144 | 14820 | 0.0 | 0.0 | 417 | 7173 | 123020 | 8.9 | 9.2 | 4.0 | – | 0 |
| 3 | `none --offload-core` | **0.82** | 2.42 | 144 | 33740 | 0.0 | 0.0 | 424 | 7037 | 0 | 14.0 | 7.0 | 5.6 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | **4.22** | 7.20 | 144 | 10003 | 26.9 | 9.8 | 757 | 6693 | 0 | 4.1 | 7.0 | 7.5 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **4.13** | 6.65 | 144 | 9048 | 27.4 | 9.6 | 743 | 7900 | 88012 | 4.5 | 9.4 | 8.4 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `none` | 1 | 48 | 23.0 | **2.09** | 8.6 | 0.37 | 0.2 | 0.0 | 0.0 (0%) | 23 |
| 1 | `none` | 2 | 51 | 22.3 | **2.28** | 8.6 | 0.39 | 0.2 | 0.0 | 0.0 (0%) | 23 |
| 1 | `none` | 3 | 77 | 24.3 | **3.17** | 9.6 | 0.40 | 0.3 | 0.0 | 0.0 (0%) | 23 |
| 2 | `none --gpu` | 1 | 48 | 19.4 | **2.48** | 6.9 | 0.36 | 0.2 | 0.0 | 0.0 (0%) | 33 |
| 2 | `none --gpu` | 2 | 51 | 19.3 | **2.64** | 7.0 | 0.36 | 0.2 | 0.0 | 0.0 (0%) | 33 |
| 2 | `none --gpu` | 3 | 77 | 23.4 | **3.29** | 8.0 | 0.34 | 0.2 | 0.0 | 0.0 (0%) | 33 |
| 3 | `none --offload-core` | 1 | 48 | 23.1 | **2.07** | 8.7 | 0.38 | 0.2 | 0.0 | 0.0 (0%) | 14 |
| 3 | `none --offload-core` | 2 | 51 | 23.2 | **2.20** | 8.9 | 0.38 | 0.2 | 0.0 | 0.0 (0%) | 14 |
| 3 | `none --offload-core` | 3 | 77 | 26.3 | **2.93** | 9.8 | 0.37 | 0.2 | 0.0 | 0.0 (0%) | 14 |
| 4 | `hybrid --pin --no-expert-prefetch` | 1 | 48 | 8.3 | **5.75** | 6.6 | 0.80 | 1.1 | 6.5 | 2.4 (28%) | 22 |
| 4 | `hybrid --pin --no-expert-prefetch` | 2 | 51 | 6.3 | **8.12** | 6.6 | 1.04 | 1.0 | 6.4 | 2.1 (33%) | 22 |
| 4 | `hybrid --pin --no-expert-prefetch` | 3 | 77 | 9.8 | **7.85** | 7.6 | 0.78 | 1.0 | 7.5 | 2.9 (30%) | 22 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 48 | 7.2 | **6.68** | 6.7 | 0.93 | 0.8 | 6.5 | 2.2 (30%) | 25 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 51 | 7.1 | **7.14** | 6.7 | 0.94 | 0.7 | 6.6 | 2.2 (31%) | 25 |
| 5 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 3 | 77 | 12.1 | **6.35** | 7.9 | 0.66 | 0.7 | 7.7 | 2.9 (24%) | 25 |
