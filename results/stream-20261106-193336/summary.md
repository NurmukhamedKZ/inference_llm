# stream-20261106-193336

date: 2026-11-06 19:33:36 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 4 0-1 -- hybrid --pin hybrid --pin --layer-read 0.3 hybrid --pin --layer-read 0.6 hybrid --pin hybrid --pin --layer-read 0.3 hybrid --pin --layer-read 0.6
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1691.38M  free = 1380.62M  (encrypted)
memory: System-wide memory free percentage: 72%
prompts: data/prefill_prompts.txt 0-1, 4 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **2.90** | 15.82 | 8 | 30974 | 51.0 | 15.5 | 1290 | 1691 | 0 |
| 2 | `hybrid --pin --layer-read 0.3` | **2.78** | 13.54 | 8 | 31350 | 82.5 | 23.0 | 1538 | 1683 | 0 |
| 3 | `hybrid --pin --layer-read 0.6` | **2.98** | 15.63 | 8 | 30645 | 61.6 | 16.3 | 1377 | 1651 | 0 |
| 4 | `hybrid --pin` | **2.51** | 15.54 | 8 | 30793 | 51.0 | 15.7 | 1188 | 1651 | 0 |
| 5 | `hybrid --pin --layer-read 0.3` | **3.06** | 14.04 | 8 | 30668 | 82.5 | 22.3 | 1545 | 1651 | 0 |
| 6 | `hybrid --pin --layer-read 0.6` | **3.13** | 15.68 | 8 | 29920 | 61.5 | 17.4 | 1361 | 1651 | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | 0 | 127 | 12.4 | **10.24** | 14.1 | 1.13 | 0.9 | 13.7 | 4.0 (32%) | 36 |
| 1 | `hybrid --pin` | 1 | 512 | 28.0 | **18.30** | 29.9 | 1.07 | 1.0 | 28.9 | 8.9 (32%) | 36 |
| 2 | `hybrid --pin --layer-read 0.3` | 0 | 127 | 16.2 | **7.84** | 28.5 | 1.76 | 0.8 | 28.5 | 7.8 (48%) | 9 |
| 2 | `hybrid --pin --layer-read 0.3` | 1 | 512 | 31.0 | **16.51** | 45.1 | 1.45 | 1.1 | 45.0 | 12.2 (39%) | 9 |
| 3 | `hybrid --pin --layer-read 0.6` | 0 | 127 | 12.5 | **10.13** | 14.1 | 1.12 | 0.9 | 13.7 | 3.7 (30%) | 30 |
| 3 | `hybrid --pin --layer-read 0.6` | 1 | 512 | 28.3 | **18.07** | 39.7 | 1.40 | 1.1 | 39.5 | 10.1 (36%) | 30 |
| 4 | `hybrid --pin` | 0 | 127 | 12.4 | **10.26** | 14.1 | 1.14 | 0.9 | 13.7 | 3.9 (32%) | 7 |
| 4 | `hybrid --pin` | 1 | 512 | 28.7 | **17.82** | 29.4 | 1.02 | 1.0 | 28.9 | 8.9 (31%) | 7 |
| 5 | `hybrid --pin --layer-read 0.3` | 0 | 127 | 15.9 | **7.97** | 28.4 | 1.78 | 0.9 | 28.5 | 7.5 (47%) | 28 |
| 5 | `hybrid --pin --layer-read 0.3` | 1 | 512 | 29.6 | **17.30** | 45.1 | 1.52 | 1.1 | 45.0 | 11.7 (40%) | 28 |
| 6 | `hybrid --pin --layer-read 0.6` | 0 | 127 | 12.8 | **9.91** | 14.0 | 1.10 | 0.8 | 13.7 | 4.1 (32%) | 6 |
| 6 | `hybrid --pin --layer-read 0.6` | 1 | 512 | 27.9 | **18.32** | 39.6 | 1.42 | 1.1 | 39.5 | 10.3 (37%) | 6 |
