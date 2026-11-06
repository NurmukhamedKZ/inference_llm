# stream-20261106-182009

date: 2026-11-06 18:20:09 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin none --gpu --pin none --gpu --pin --moe-cache 2000 none --gpu --pin --moe-cache 4000 none --gpu none --gpu --moe-cache 2000 none --gpu --moe-cache 4000 none --gpu --pin --moe-cache 6000 none --gpu --moe-cache 6000
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 2048.00M  used = 921.25M  free = 1126.75M  (encrypted)
memory: System-wide memory free percentage: 76%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **4.09** | 4.89 | 64 | 19383 | 29.0 | 7.5 | 1400 | 921 | 0 | 1.1 | 7.3 | – | 0 |
| 2 | `none --gpu --pin` | **1.43** | 1.53 | 64 | 19651 | 0.0 | 0.0 | 434 | 921 | 0 | 2.3 | 7.7 | – | 0 |
| 3 | `none --gpu --pin --moe-cache 2000` | **0.82** | 1.49 | 64 | 22493 | 0.0 | 0.0 | 376 | 921 | 0 | 4.7 | 10.1 | 51.06 | 0 |
| 4 | `none --gpu --pin --moe-cache 4000` | **0.89** | 1.51 | 64 | 20096 | 0.0 | 0.0 | 377 | 1221 | 22740 | 5.5 | 12.0 | 63.12 | 0 |
| 5 | `none --gpu` | **1.30** | 1.48 | 64 | 21558 | 0.0 | 0.0 | 453 | 1181 | 0 | 2.5 | 8.1 | – | 0 |
| 6 | `none --gpu --moe-cache 2000` | **0.81** | 1.48 | 64 | 23018 | 0.0 | 0.0 | 380 | 1133 | 0 | 5.5 | 10.2 | 51.06 | 0 |
| 7 | `none --gpu --moe-cache 4000` | **0.86** | 1.48 | 64 | 20183 | 0.0 | 0.0 | 388 | 1907 | 54664 | 6.1 | 12.2 | 63.12 | 0 |
| 8 | `none --gpu --pin --moe-cache 6000` | **0.95** | 1.38 | 64 | 17374 | 0.0 | 0.0 | 386 | 2937 | 144148 | 6.6 | 14.2 | 68.70 | 0 |
| 9 | `none --gpu --moe-cache 6000` | **0.93** | 1.46 | 64 | 17372 | 0.0 | 0.0 | 381 | 2859 | 94308 | 6.1 | 14.1 | 68.70 | 0 |
