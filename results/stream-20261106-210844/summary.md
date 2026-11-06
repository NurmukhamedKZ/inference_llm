# stream-20261106-210844

date: 2026-11-06 21:08:44 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 4 2-2 -- hybrid --pin hybrid --pin --gpu --ubatch 2048 hybrid --pin hybrid --pin --gpu --ubatch 2048
lock: waited 426 s, held by: pid 84636, since 2026-11-06 21:01:23, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin hybrid --pin --hint-threads 1 hybrid --pin hybrid --pin --hint-threads 1
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2377.94M  free = 694.06M  (encrypted)
memory: System-wide memory free percentage: 72%
prompts: data/prefill_prompts.txt 2-2, 4 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **2.37** | 18.80 | 4 | 28825 | 110.7 | 29.4 | 1027 | 2378 | 0 | 2.7 | 8.0 | 13.2 | – | 0 |
| 2 | `hybrid --pin --gpu --ubatch 2048` | **2.10** | 41.78 | 4 | 30568 | 41.9 | 10.9 | 857 | 2362 | 0 | 1.3 | 9.8 | 12.8 | – | 0 |
| 3 | `hybrid --pin` | **2.28** | 18.38 | 4 | 28662 | 110.7 | 27.7 | 997 | 2362 | 0 | 2.0 | 7.9 | 13.2 | – | 0 |
| 4 | `hybrid --pin --gpu --ubatch 2048` | **2.27** | 42.40 | 4 | 30657 | 41.8 | 10.0 | 858 | 2354 | 0 | 1.5 | 10.1 | 13.0 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | 2 | 2048 | 108.9 | **18.80** | 104.6 | 0.96 | 1.2 | 102.4 | 26.9 (25%) | 65 |
| 2 | `hybrid --pin --gpu --ubatch 2048` | 2 | 2048 | 49.0 | **41.78** | 35.0 | 0.71 | 0.6 | 33.6 | 8.3 (17%) | 78 |
| 3 | `hybrid --pin` | 2 | 2048 | 111.4 | **18.38** | 104.6 | 0.94 | 1.2 | 102.4 | 25.4 (23%) | 67 |
| 4 | `hybrid --pin --gpu --ubatch 2048` | 2 | 2048 | 48.3 | **42.40** | 35.0 | 0.73 | 0.5 | 33.5 | 7.9 (16%) | 78 |
