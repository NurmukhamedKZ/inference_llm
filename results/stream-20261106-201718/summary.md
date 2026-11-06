# stream-20261106-201718

date: 2026-11-06 20:17:19 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 4 2-2 -- hybrid --pin hybrid --pin --ubatch 2048 hybrid --pin hybrid --pin --ubatch 2048
lock: waited 43 s, held by: pid 27043, since 2026-11-06 20:15:55, zsh -c build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -p data/trace_prompts.txt --mode hybrid --pin -n 24 --prompts 1-1 2>/dev/null; build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -p data/trace_prompts.txt --mode hybrid --pin --predict 10 -n 24 --prompts 1-1 2>/dev/null
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2072.19M  free = 999.81M  (encrypted)
memory: System-wide memory free percentage: 74%
prompts: data/prefill_prompts.txt 2-2, 4 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | wired GB max | RSS GB max | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **3.08** | 21.00 | 4 | 27337 | 110.7 | 30.9 | 1115 | 2072 | 7.6 | 13.7 | 0 |
| 2 | `hybrid --pin --ubatch 2048` | **2.80** | 42.43 | 4 | 29057 | 41.8 | 11.9 | 860 | 2072 | 8.3 | 13.7 | 0 |
| 3 | `hybrid --pin` | **3.05** | 21.50 | 4 | 27141 | 110.5 | 28.3 | 1129 | 2072 | 7.5 | 14.3 | 0 |
| 4 | `hybrid --pin --ubatch 2048` | **2.82** | 43.57 | 4 | 28891 | 41.8 | 10.7 | 834 | 2064 | 7.8 | 14.3 | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | 2 | 2048 | 97.5 | **20.99** | 104.3 | 1.07 | 1.1 | 102.4 | 28.1 (29%) | 70 |
| 2 | `hybrid --pin --ubatch 2048` | 2 | 2048 | 48.3 | **42.43** | 34.6 | 0.72 | 1.5 | 33.5 | 9.5 (20%) | 32 |
| 3 | `hybrid --pin` | 2 | 2048 | 95.3 | **21.50** | 104.2 | 1.09 | 1.1 | 102.2 | 26.1 (27%) | 70 |
| 4 | `hybrid --pin --ubatch 2048` | 2 | 2048 | 47.0 | **43.57** | 34.5 | 0.73 | 1.5 | 33.5 | 8.5 (18%) | 11 |
