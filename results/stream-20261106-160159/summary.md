# stream-20261106-160159

date: 2026-11-06 16:01:59 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- none none --pin observe --pin madvise --pin rdadvise --pin pread --pin pread --pin --predict 10 pread --pin --predict 16 none
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 2048.00M  used = 1057.56M  free = 990.44M  (encrypted)
memory: System-wide memory free percentage: 75%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `none` | **1.31** | 1.54 | 144 | 24537 | 0.0 | 0.0 | 476 | 1058 | 0 |
| 2 | `none --pin` | **1.50** | 1.69 | 144 | 20141 | 0.0 | 0.0 | 454 | 1058 | 0 |
| 3 | `observe --pin` | **1.50** | 1.69 | 144 | 19746 | 0.0 | 0.0 | 446 | 1058 | 0 |
| 4 | `madvise --pin` | **2.44** | 3.56 | 144 | 20248 | 0.0 | 0.0 | 806 | 1058 | 0 |
| 5 | `rdadvise --pin` | **4.21** | 4.29 | 144 | 19196 | 0.0 | 0.0 | 1301 | 1058 | 0 |
| 6 | `pread --pin` | **3.23** | 5.40 | 144 | 38 | 93.4 | 13.0 | 1157 | 1050 | 0 |
| 7 | `pread --pin --predict 10` | **2.00** | 5.52 | 144 | 25 | 116.7 | 12.8 | 1066 | 1050 | 0 |
| 8 | `pread --pin --predict 16` | **1.73** | 5.54 | 144 | 26 | 154.0 | 12.0 | 1215 | 1050 | 0 |
| 9 | `none` | **1.37** | 1.56 | 144 | 22651 | 0.0 | 0.0 | 466 | 1050 | 0 |
