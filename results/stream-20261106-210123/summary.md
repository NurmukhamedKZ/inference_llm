# stream-20261106-210123

date: 2026-11-06 21:01:23 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin hybrid --pin --hint-threads 1 hybrid --pin hybrid --pin --hint-threads 1
lock: waited 298 s, held by: pid 77259, since 2026-11-06 20:55:38, zsh ./bench_llama.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 2 512 0
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 1b948a456 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2457.94M  free = 614.06M  (encrypted)
memory: System-wide memory free percentage: 72%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **3.67** | 5.23 | 144 | 19118 | 40.8 | 10.2 | 1240 | 2458 | 0 | 2.3 | 7.5 | – | 0 |
| 2 | `hybrid --pin --hint-threads 1` | **3.54** | 5.13 | 144 | 19492 | 40.9 | 10.9 | 1172 | 2418 | 0 | 2.5 | 7.6 | – | 0 |
| 3 | `hybrid --pin` | **3.53** | 5.23 | 144 | 18931 | 40.6 | 10.5 | 1188 | 2410 | 0 | 2.1 | 7.2 | – | 0 |
| 4 | `hybrid --pin --hint-threads 1` | **3.34** | 4.83 | 144 | 20613 | 41.0 | 12.6 | 1177 | 2410 | 0 | 2.8 | 8.5 | – | 0 |
