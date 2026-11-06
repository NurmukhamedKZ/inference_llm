# stream-20261106-211953

date: 2026-11-06 21:19:53 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch observe --pin --fixed --no-expert-prefetch rdadvise --pin --fixed --no-expert-prefetch hybrid --pin --no-expert-prefetch
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 1b948a456 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2337.94M  free = 734.06M  (encrypted)
memory: System-wide memory free percentage: 77%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **3.52** | 4.89 | 144 | 19706 | 40.4 | 12.2 | 1120 | 2338 | 0 | 2.5 | 7.7 | – | 0 |
| 2 | `observe --pin --fixed --no-expert-prefetch` | **4.43** | 19.68 | 144 | 1 | 0.0 | 0.0 | 20 | 2338 | 0 | 0.3 | 7.8 | – | 0 |
| 3 | `rdadvise --pin --fixed --no-expert-prefetch` | **4.59** | 19.01 | 144 | 0 | 0.0 | 0.0 | 9 | 2330 | 0 | 0.0 | 7.8 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | **3.44** | 4.95 | 144 | 19061 | 40.6 | 11.5 | 1065 | 2322 | 0 | 1.8 | 7.5 | – | 0 |
