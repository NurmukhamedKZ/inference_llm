# stream-20261106-192433

date: 2026-11-06 19:24:33 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- observe --pin --fixed observe --pin --fixed --extra-sync observe --gpu --pin --fixed observe --gpu --pin --fixed --extra-sync observe --gpu --pin --fixed --moe-cache 2000 observe --gpu --pin --fixed --moe-cache 2000 --extra-sync hybrid --pin observe --pin --fixed
lock: waited 213 s, held by: pid 55968, since 2026-11-06 19:19:21, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 4 0-1 -- hybrid --pin hybrid --pin --gpu hybrid --pin hybrid --pin --gpu
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1715.38M  free = 1356.62M  (encrypted)
memory: System-wide memory free percentage: 66%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `observe --pin --fixed` | **5.99** | 22.77 | 64 | 3 | 0.0 | 0.0 | 1563 | 1715 | 0 | 0.3 | 7.7 | – | 0 |
| 2 | `observe --pin --fixed --extra-sync` | **5.90** | 22.68 | 64 | 0 | 0.0 | 0.0 | 1581 | 1715 | 0 | 0.2 | 7.8 | – | 0 |
| 3 | `observe --gpu --pin --fixed` | **5.95** | 37.27 | 64 | 1 | 0.0 | 0.0 | 1595 | 1715 | 0 | 0.2 | 8.0 | – | 0 |
| 4 | `observe --gpu --pin --fixed --extra-sync` | **4.38** | 42.08 | 64 | 0 | 0.0 | 0.0 | 1574 | 1715 | 0 | 0.3 | 8.2 | – | 0 |
| 5 | `observe --gpu --pin --fixed --moe-cache 2000` | **6.67** | 60.36 | 64 | 3 | 0.0 | 0.0 | 1553 | 1715 | 0 | 0.2 | 9.9 | 99.19 | 0 |
| 6 | `observe --gpu --pin --fixed --moe-cache 2000 --extra-sync` | **6.59** | 69.44 | 64 | 3 | 0.0 | 0.0 | 1553 | 1715 | 0 | 0.3 | 10.0 | 99.19 | 0 |
| 7 | `hybrid --pin` | **3.53** | 4.46 | 64 | 22207 | 29.3 | 8.8 | 1400 | 1699 | 0 | 1.7 | 7.6 | – | 0 |
| 8 | `observe --pin --fixed` | **6.55** | 23.87 | 64 | 3 | 0.0 | 0.0 | 1503 | 1699 | 0 | 0.4 | 7.6 | – | 0 |
