# stream-20261106-191921

date: 2026-11-06 19:19:21 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 4 0-1 -- hybrid --pin hybrid --pin --gpu hybrid --pin hybrid --pin --gpu
lock: waited 572 s, held by: pid 55096, since 2026-11-06 19:09:37, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin hybrid --pin --by-matrix observe --pin --fixed observe --gpu --pin --fixed observe --gpu --pin --fixed --moe-cache 2000 hybrid --pin hybrid --pin --by-matrix
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1723.38M  free = 1348.62M  (encrypted)
memory: System-wide memory free percentage: 67%
prompts: data/prefill_prompts.txt 0-1, 4 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **2.88** | 16.41 | 8 | 30646 | 50.9 | 14.8 | 1211 | 1723 | 0 |
| 2 | `hybrid --pin --gpu` | **2.38** | 19.30 | 8 | 31523 | 50.8 | 14.2 | 1410 | 1723 | 0 |
| 3 | `hybrid --pin` | **2.97** | 16.65 | 8 | 30657 | 50.9 | 14.0 | 1221 | 1715 | 0 |
| 4 | `hybrid --pin --gpu` | **2.44** | 19.96 | 8 | 31331 | 50.8 | 12.9 | 1425 | 1715 | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | 0 | 127 | 12.4 | **10.23** | 14.0 | 1.13 | 0.9 | 13.7 | 3.8 (31%) | 14 |
| 1 | `hybrid --pin` | 1 | 512 | 26.5 | **19.31** | 29.4 | 1.11 | 1.0 | 28.9 | 8.0 (30%) | 14 |
| 2 | `hybrid --pin --gpu` | 0 | 127 | 10.8 | **11.75** | 13.9 | 1.29 | 0.5 | 13.5 | 3.8 (35%) | 54 |
| 2 | `hybrid --pin --gpu` | 1 | 512 | 22.3 | **22.96** | 29.4 | 1.32 | 0.5 | 28.9 | 7.5 (34%) | 54 |
| 3 | `hybrid --pin` | 0 | 127 | 12.3 | **10.35** | 14.0 | 1.14 | 0.8 | 13.7 | 3.6 (29%) | 26 |
| 3 | `hybrid --pin` | 1 | 512 | 26.1 | **19.61** | 29.4 | 1.13 | 1.0 | 28.9 | 7.7 (29%) | 26 |
| 4 | `hybrid --pin --gpu` | 0 | 127 | 10.8 | **11.75** | 14.0 | 1.29 | 0.6 | 13.6 | 3.3 (31%) | 60 |
| 4 | `hybrid --pin --gpu` | 1 | 512 | 21.2 | **24.15** | 29.4 | 1.39 | 0.6 | 28.9 | 6.8 (32%) | 60 |
