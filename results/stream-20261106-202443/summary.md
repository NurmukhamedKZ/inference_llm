# stream-20261106-202443

date: 2026-11-06 20:24:43 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin hybrid --pin --resident-first hybrid --pin hybrid --pin --resident-first
lock: waited 406 s, held by: pid 32216, since 2026-11-06 20:17:18, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 4 2-2 -- hybrid --pin hybrid --pin --ubatch 2048 hybrid --pin hybrid --pin --ubatch 2048
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 1b948a456 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2056.19M  free = 1015.81M  (encrypted)
memory: System-wide memory free percentage: 74%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **4.14** | 4.54 | 64 | 19614 | 28.9 | 8.6 | 1399 | 2056 | 0 | 1.0 | 7.4 | – | 0 |
| 2 | `hybrid --pin --resident-first` | **3.92** | 4.69 | 64 | 18922 | 28.9 | 7.5 | 1339 | 2048 | 0 | 0.9 | 7.4 | – | 0 |
| 3 | `hybrid --pin` | **4.28** | 4.84 | 64 | 18927 | 28.8 | 7.1 | 1434 | 2048 | 0 | 0.8 | 7.3 | – | 0 |
| 4 | `hybrid --pin --resident-first` | **3.89** | 4.71 | 64 | 18280 | 28.8 | 7.4 | 1348 | 2048 | 0 | 1.2 | 7.3 | – | 0 |
