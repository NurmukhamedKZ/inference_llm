# stream-20261106-174754

date: 2026-11-06 17:47:54 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin hybrid --pin rdadvise --pin
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1746.81M  free = 1325.19M  (encrypted)
memory: System-wide memory free percentage: 73%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **4.08** | 4.55 | 64 | 20611 | 29.1 | 7.8 | 1410 | 1731 | 0 |
| 2 | `hybrid --pin` | **3.88** | 4.54 | 64 | 21137 | 29.1 | 7.7 | 1418 | 1675 | 0 |
| 3 | `rdadvise --pin` | **3.76** | 3.96 | 64 | 21541 | 0.0 | 0.0 | 1436 | 1659 | 0 |
