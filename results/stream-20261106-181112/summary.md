# stream-20261106-181112

date: 2026-11-06 18:11:12 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin hybrid --pin --by-matrix hybrid --pin hybrid --pin --by-matrix
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 2048.00M  used = 977.25M  free = 1070.75M  (encrypted)
memory: System-wide memory free percentage: 74%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **4.26** | 5.64 | 144 | 18189 | 40.5 | 9.5 | 1322 | 977 | 0 |
| 2 | `hybrid --pin --by-matrix` | **4.38** | 5.47 | 144 | 19131 | 40.6 | 10.6 | 1371 | 977 | 0 |
| 3 | `hybrid --pin` | **4.11** | 5.41 | 144 | 19438 | 40.7 | 10.2 | 1323 | 945 | 0 |
| 4 | `hybrid --pin --by-matrix` | **4.34** | 5.56 | 144 | 20082 | 40.9 | 10.6 | 1391 | 937 | 0 |
