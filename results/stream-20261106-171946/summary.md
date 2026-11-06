# stream-20261106-171946

date: 2026-11-06 17:19:46 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- rdadvise --pin hybrid --pin rdadvise --pin --predict 5 rdadvise --pin --predict 10 hybrid --pin --cthreads 6
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 2048.00M  used = 1256.25M  free = 791.75M  (encrypted)
memory: System-wide memory free percentage: 81%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `rdadvise --pin` | **4.40** | 4.73 | 144 | 16664 | 0.0 | 0.0 | 1228 | 1256 | 0 |
| 2 | `hybrid --pin` | **4.41** | 5.60 | 144 | 17893 | 40.5 | 10.8 | 1297 | 1240 | 0 |
| 3 | `rdadvise --pin --predict 5` | **2.72** | 4.27 | 144 | 19959 | 0.0 | 0.0 | 1078 | 1240 | 0 |
| 4 | `rdadvise --pin --predict 10` | **2.65** | 4.23 | 144 | 20678 | 0.0 | 0.0 | 1268 | 1202 | 0 |
| 5 | `hybrid --pin --cthreads 6` | **4.13** | 5.37 | 144 | 19497 | 40.8 | 11.0 | 1355 | 1196 | 0 |
