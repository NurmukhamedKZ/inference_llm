# stream-20261106-201145

date: 2026-11-06 20:11:45 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 4 1-1 -- hybrid --pin hybrid --pin --layer-ahead 256 hybrid --pin hybrid --pin --layer-ahead 256
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2096.19M  free = 975.81M  (encrypted)
memory: System-wide memory free percentage: 75%
prompts: data/prefill_prompts.txt 1-1, 4 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **2.96** | 20.28 | 4 | 31346 | 36.8 | 8.8 | 1342 | 2096 | 0 |
| 2 | `hybrid --pin --layer-ahead 256` | **2.90** | 23.05 | 4 | 32662 | 54.4 | 2.8 | 1635 | 2096 | 0 |
| 3 | `hybrid --pin` | **3.00** | 20.12 | 4 | 31534 | 36.9 | 9.3 | 1418 | 2096 | 0 |
| 4 | `hybrid --pin --layer-ahead 256` | **3.08** | 22.88 | 4 | 32188 | 54.5 | 2.4 | 1631 | 2080 | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | 1 | 512 | 25.2 | **20.28** | 29.1 | 1.15 | 1.0 | 28.5 | 6.6 (26%) | 4 |
| 2 | `hybrid --pin --layer-ahead 256` | 1 | 512 | 22.2 | **23.05** | 44.8 | 2.02 | 1.5 | 46.1 | 0.3 (1%) | 4 |
| 3 | `hybrid --pin` | 1 | 512 | 25.4 | **20.12** | 29.1 | 1.14 | 1.0 | 28.5 | 7.1 (28%) | 3 |
| 4 | `hybrid --pin --layer-ahead 256` | 1 | 512 | 22.4 | **22.88** | 44.8 | 2.00 | 1.5 | 46.2 | 0.3 (1%) | 4 |
