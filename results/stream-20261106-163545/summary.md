# stream-20261106-163545

date: 2026-11-06 16:35:45 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- rdadvise --pin rdadvise --pin --predict 10 rdadvise --pin --predict 20 rdadvise --pin --gpu rdadvise --pin --cthreads 6 pread --pin --threads 16 rdadvise --pin --q1 0.9 rdadvise --pin --q1 0.8
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 2048.00M  used = 1049.56M  free = 998.44M  (encrypted)
memory: System-wide memory free percentage: 76%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `rdadvise --pin` | **4.42** | 4.63 | 144 | 18680 | 0.0 | 0.0 | 1329 | 1050 | 0 |
| 2 | `rdadvise --pin --predict 10` | **2.65** | 4.45 | 144 | 18971 | 0.0 | 0.0 | 1185 | 1050 | 0 |
| 3 | `rdadvise --pin --predict 20` | **2.11** | 4.53 | 144 | 19624 | 0.0 | 0.0 | 1913 | 1050 | 0 |
| 4 | `rdadvise --pin --gpu` | **3.34** | 5.07 | 144 | 18075 | 0.0 | 0.0 | 1134 | 1050 | 0 |
| 5 | `rdadvise --pin --cthreads 6` | **4.61** | 4.49 | 144 | 18211 | 0.0 | 0.0 | 1314 | 1050 | 0 |
| 6 | `pread --pin --threads 16` | **3.31** | 5.45 | 144 | 27 | 92.2 | 10.5 | 1173 | 1050 | 0 |
| 7 | `rdadvise --pin --q1 0.9` | **4.75** | 5.44 | 144 | 14150 | 0.0 | 0.0 | 1160 | 1050 | 0 |
| 8 | `rdadvise --pin --q1 0.8` | **5.21** | 6.13 | 144 | 11309 | 0.0 | 0.0 | 1081 | 1050 | 0 |
