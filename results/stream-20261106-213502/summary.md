# stream-20261106-213502

date: 2026-11-06 21:35:02 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin hybrid --pin --ubatch 4096 hybrid --pin --ubatch 2048 hybrid --pin --offload-core hybrid --pin hybrid --pin --ubatch 4096 hybrid --pin --ubatch 2048 hybrid --pin --offload-core
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 1 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2305.94M  free = 766.06M  (encrypted)
memory: System-wide memory free percentage: 77%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **4.07** | 5.25 | 144 | 19473 | 40.6 | 11.4 | 1303 | 2306 | 0 | 2.0 | 7.4 | 13.8 | – | 0 |
| 2 | `hybrid --pin --ubatch 4096` | **4.09** | 5.31 | 144 | 20457 | 40.9 | 10.8 | 1345 | 2306 | 0 | 1.7 | 8.0 | 13.6 | – | 0 |
| 3 | `hybrid --pin --ubatch 2048` | **3.61** | 5.38 | 144 | 19698 | 40.7 | 10.4 | 1246 | 2298 | 0 | 1.9 | 7.7 | 13.8 | – | 0 |
| 4 | `hybrid --pin --offload-core` | **3.30** | 5.22 | 144 | 20348 | 40.8 | 11.3 | 1215 | 2298 | 0 | 2.3 | 8.1 | 13.4 | – | 0 |
| 5 | `hybrid --pin` | **2.93** | 5.00 | 144 | 21994 | 41.1 | 12.3 | 1141 | 2298 | 0 | 3.9 | 7.8 | 12.7 | – | 0 |
| 6 | `hybrid --pin --ubatch 4096` | **3.25** | 5.10 | 144 | 22839 | 41.3 | 11.4 | 1265 | 2274 | 0 | 2.8 | 8.1 | 12.7 | – | 0 |
| 7 | `hybrid --pin --ubatch 2048` | **3.36** | 5.02 | 144 | 21873 | 41.0 | 11.6 | 1247 | 2274 | 0 | 2.6 | 8.4 | 13.0 | – | 0 |
| 8 | `hybrid --pin --offload-core` | **3.29** | 5.11 | 144 | 21790 | 41.1 | 11.3 | 1233 | 2266 | 0 | 2.7 | 8.3 | 12.9 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | 1 | 37 | 8.5 | **4.35** | 10.1 | 1.19 | 0.8 | 9.8 | 2.5 (29%) | 0 |
| 1 | `hybrid --pin` | 2 | 40 | 8.1 | **4.96** | 9.7 | 1.21 | 0.8 | 9.5 | 2.3 (29%) | 0 |
| 1 | `hybrid --pin` | 3 | 66 | 10.6 | **6.20** | 12.0 | 1.13 | 0.8 | 11.7 | 3.5 (33%) | 0 |
| 2 | `hybrid --pin --ubatch 4096` | 1 | 37 | 8.6 | **4.30** | 10.2 | 1.19 | 0.8 | 9.9 | 2.5 (30%) | 0 |
| 2 | `hybrid --pin --ubatch 4096` | 2 | 40 | 8.2 | **4.90** | 9.8 | 1.20 | 0.8 | 9.5 | 2.3 (29%) | 0 |
| 2 | `hybrid --pin --ubatch 4096` | 3 | 66 | 10.2 | **6.50** | 12.1 | 1.19 | 0.8 | 11.8 | 3.2 (32%) | 0 |
| 3 | `hybrid --pin --ubatch 2048` | 1 | 37 | 8.3 | **4.46** | 10.1 | 1.22 | 0.8 | 9.9 | 2.3 (27%) | 0 |
| 3 | `hybrid --pin --ubatch 2048` | 2 | 40 | 8.2 | **4.86** | 9.8 | 1.19 | 0.8 | 9.5 | 2.3 (28%) | 0 |
| 3 | `hybrid --pin --ubatch 2048` | 3 | 66 | 10.0 | **6.57** | 12.0 | 1.19 | 0.8 | 11.7 | 3.1 (30%) | 0 |
| 4 | `hybrid --pin --offload-core` | 1 | 37 | 9.4 | **3.93** | 10.2 | 1.08 | 0.5 | 9.9 | 3.0 (32%) | 0 |
| 4 | `hybrid --pin --offload-core` | 2 | 40 | 7.9 | **5.04** | 9.8 | 1.24 | 0.6 | 9.5 | 2.2 (28%) | 0 |
| 4 | `hybrid --pin --offload-core` | 3 | 66 | 10.0 | **6.58** | 12.0 | 1.20 | 0.6 | 11.8 | 2.9 (29%) | 0 |
| 5 | `hybrid --pin` | 1 | 37 | 9.0 | **4.09** | 10.3 | 1.14 | 0.8 | 10.0 | 2.6 (29%) | 2 |
| 5 | `hybrid --pin` | 2 | 40 | 8.8 | **4.53** | 9.9 | 1.12 | 0.8 | 9.6 | 2.7 (31%) | 2 |
| 5 | `hybrid --pin` | 3 | 66 | 10.7 | **6.16** | 12.2 | 1.14 | 0.8 | 11.9 | 3.4 (32%) | 2 |
| 6 | `hybrid --pin --ubatch 4096` | 1 | 37 | 8.9 | **4.15** | 10.3 | 1.15 | 0.8 | 10.0 | 2.6 (29%) | 0 |
| 6 | `hybrid --pin --ubatch 4096` | 2 | 40 | 8.5 | **4.72** | 9.9 | 1.17 | 0.8 | 9.6 | 2.5 (30%) | 0 |
| 6 | `hybrid --pin --ubatch 4096` | 3 | 66 | 10.7 | **6.19** | 12.3 | 1.16 | 0.8 | 12.0 | 3.3 (31%) | 0 |
| 7 | `hybrid --pin --ubatch 2048` | 1 | 37 | 8.9 | **4.18** | 10.2 | 1.15 | 0.8 | 9.9 | 2.5 (29%) | 0 |
| 7 | `hybrid --pin --ubatch 2048` | 2 | 40 | 9.1 | **4.38** | 9.9 | 1.08 | 0.8 | 9.6 | 3.1 (34%) | 0 |
| 7 | `hybrid --pin --ubatch 2048` | 3 | 66 | 10.5 | **6.30** | 12.1 | 1.16 | 0.8 | 11.8 | 3.1 (29%) | 0 |
| 8 | `hybrid --pin --offload-core` | 1 | 37 | 8.8 | **4.20** | 10.3 | 1.16 | 0.6 | 10.0 | 2.3 (26%) | 0 |
| 8 | `hybrid --pin --offload-core` | 2 | 40 | 8.8 | **4.53** | 9.9 | 1.12 | 0.6 | 9.6 | 2.6 (30%) | 0 |
| 8 | `hybrid --pin --offload-core` | 3 | 66 | 10.3 | **6.39** | 12.2 | 1.18 | 0.6 | 11.9 | 3.1 (30%) | 0 |
