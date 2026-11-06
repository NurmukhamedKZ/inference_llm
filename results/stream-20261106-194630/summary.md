# stream-20261106-194630

date: 2026-11-06 19:46:30 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 4 0-1 -- hybrid --pin hybrid --pin --resident-once hybrid --pin hybrid --pin --resident-once
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2139.31M  free = 932.69M  (encrypted)
memory: System-wide memory free percentage: 74%
prompts: data/prefill_prompts.txt 0-1, 4 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **2.97** | 16.77 | 8 | 29418 | 50.7 | 13.9 | 1250 | 2139 | 0 |
| 2 | `hybrid --pin --resident-once` | **3.06** | 16.25 | 8 | 28846 | 50.7 | 18.8 | 1204 | 2139 | 0 |
| 3 | `hybrid --pin` | **3.12** | 16.84 | 8 | 28692 | 50.6 | 12.9 | 1239 | 2139 | 0 |
| 4 | `hybrid --pin --resident-once` | **3.10** | 15.71 | 8 | 29220 | 50.8 | 18.7 | 1133 | 2131 | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | 0 | 127 | 12.4 | **10.22** | 13.9 | 1.12 | 0.8 | 13.5 | 3.6 (29%) | 1 |
| 1 | `hybrid --pin` | 1 | 512 | 25.7 | **19.94** | 29.4 | 1.14 | 1.0 | 28.9 | 7.4 (29%) | 1 |
| 2 | `hybrid --pin --resident-once` | 0 | 127 | 12.8 | **9.94** | 13.8 | 1.08 | 0.9 | 13.5 | 4.9 (39%) | 10 |
| 2 | `hybrid --pin --resident-once` | 1 | 512 | 26.6 | **19.28** | 29.3 | 1.10 | 1.0 | 28.9 | 10.4 (39%) | 10 |
| 3 | `hybrid --pin` | 0 | 127 | 12.2 | **10.40** | 13.9 | 1.14 | 0.8 | 13.5 | 3.0 (24%) | 0 |
| 3 | `hybrid --pin` | 1 | 512 | 25.7 | **19.91** | 29.4 | 1.14 | 1.0 | 28.8 | 7.3 (28%) | 0 |
| 4 | `hybrid --pin --resident-once` | 0 | 127 | 12.9 | **9.81** | 13.9 | 1.08 | 0.8 | 13.6 | 4.9 (38%) | 7 |
| 4 | `hybrid --pin --resident-once` | 1 | 512 | 27.7 | **18.47** | 29.5 | 1.07 | 1.0 | 28.9 | 10.5 (38%) | 7 |
