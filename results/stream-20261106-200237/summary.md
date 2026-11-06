# stream-20261106-200237

date: 2026-11-06 20:02:37 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin hybrid --pin --predict 10 hybrid --pin --predict 15 hybrid --pin --predict 20 hybrid --pin --predict 10 --pred-limit 15 hybrid --pin --predict 10 --pred-depth 2 hybrid --pin
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 1b948a456 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2011.31M  free = 1060.69M  (encrypted)
memory: System-wide memory free percentage: 74%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **4.40** | 4.88 | 64 | 18327 | 28.8 | 6.9 | 1435 | 2011 | 0 | 0.7 | 7.3 | – | 0 |
| 2 | `hybrid --pin --predict 10` | **3.95** | 4.52 | 64 | 19145 | 28.8 | 7.6 | 1566 | 2011 | 0 | 2.3 | 7.4 | – | 0 |
| 3 | `hybrid --pin --predict 15` | **3.70** | 4.68 | 64 | 19190 | 28.8 | 8.2 | 1621 | 2011 | 0 | 1.9 | 7.3 | – | 0 |
| 4 | `hybrid --pin --predict 20` | **3.44** | 4.81 | 64 | 19258 | 28.8 | 7.3 | 1601 | 2011 | 0 | 1.7 | 7.3 | – | 0 |
| 5 | `hybrid --pin --predict 10 --pred-limit 15` | **4.12** | 4.57 | 64 | 18804 | 28.8 | 7.2 | 1555 | 2003 | 0 | 1.9 | 7.4 | – | 0 |
| 6 | `hybrid --pin --predict 10 --pred-depth 2` | **3.84** | 4.73 | 64 | 19003 | 28.8 | 7.1 | 1608 | 2003 | 0 | 1.6 | 7.3 | – | 0 |
| 7 | `hybrid --pin` | **4.36** | 4.80 | 64 | 18887 | 28.8 | 6.8 | 1360 | 2003 | 0 | 1.0 | 7.3 | – | 0 |
