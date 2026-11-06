# stream-20261106-184759

date: 2026-11-06 18:47:59 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin rdadvise --gpu --pin rdadvise --gpu --pin --moe-cache 2000
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 4096.00M  used = 2391.31M  free = 1704.69M  (encrypted)
memory: System-wide memory free percentage: 83%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **4.17** | 4.54 | 64 | 18350 | 28.7 | 8.0 | 1351 | 2391 | 0 | 1.1 | 7.4 | – | 0 |
| 2 | `rdadvise --gpu --pin` | **3.23** | 4.83 | 64 | 18361 | 0.0 | 0.0 | 1305 | 1790 | 0 | 1.0 | 7.7 | – | 0 |
| 3 | `rdadvise --gpu --pin --moe-cache 2000` | **2.12** | 2.73 | 64 | 21394 | 0.0 | 0.0 | 1128 | 1774 | 0 | 2.2 | 9.9 | 52.17 | 0 |
