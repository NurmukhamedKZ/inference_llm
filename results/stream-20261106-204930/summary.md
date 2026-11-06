# stream-20261106-204930

date: 2026-11-06 20:49:30 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin hybrid --pin --hint-threads 1 hybrid --pin --hint-threads 2 hybrid --pin --hint-threads 4 hybrid --pin
lock: waited 198 s, held by: pid 76138, since 2026-11-06 20:46:11, zsh -c build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -p data/trace_prompts.txt --mode hybrid --pin -n 8 --prompts 1-1 2>/dev/null | cut -c1-200; for f in '' '--layer-ahead 64' '--resident-once'; do build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf --mode hybrid --pin ${=f} --ppl data/quality.txt --chunks 1 2>/dev/null; done
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 1b948a456 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2473.94M  free = 598.06M  (encrypted)
memory: System-wide memory free percentage: 73%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **3.70** | 4.43 | 64 | 20913 | 29.0 | 9.2 | 1356 | 2474 | 0 | 1.6 | 8.0 | – | 0 |
| 2 | `hybrid --pin --hint-threads 1` | **4.05** | 4.58 | 64 | 19614 | 29.1 | 8.2 | 1354 | 2458 | 0 | 0.8 | 7.6 | – | 0 |
| 3 | `hybrid --pin --hint-threads 2` | **3.63** | 4.47 | 64 | 20148 | 29.0 | 8.5 | 1314 | 2458 | 0 | 0.9 | 7.7 | – | 0 |
| 4 | `hybrid --pin --hint-threads 4` | **3.58** | 4.55 | 64 | 19657 | 29.1 | 8.0 | 1291 | 2458 | 0 | 0.9 | 7.6 | – | 0 |
| 5 | `hybrid --pin` | **3.62** | 4.51 | 64 | 19553 | 29.0 | 8.1 | 1279 | 2458 | 0 | 0.9 | 7.6 | – | 0 |
