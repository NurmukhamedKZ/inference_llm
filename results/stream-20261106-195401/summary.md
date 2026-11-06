# stream-20261106-195401

date: 2026-11-06 19:54:01 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 4 0-1 -- hybrid --pin hybrid --pin --no-offload hybrid --pin --gpu hybrid --pin hybrid --pin --no-offload hybrid --pin --gpu
lock: waited 89 s, held by: pid 99824, since 2026-11-06 19:51:50, zsh -c build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -p data/trace_prompts.txt --mode hybrid --pin -n 16 --prompts 1-1 -o /private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm/6eafd9ae-1b85-414c-a034-f8d248eeb587/scratchpad/a.tsv 2>/dev/null; build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -p data/trace_prompts.txt --mode hybrid --pin --predict 10 -n 16 --prompts 1-1 -o /private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm/6eafd9ae-1b85-414c-a034-f8d248eeb587/scratchpad/b.tsv 2>/dev/null; build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -p data/trace_prompts.txt --mode hybrid --pin --resident-first -n 16 --prompts 1-1 -o /private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm/6eafd9ae-1b85-414c-a034-f8d248eeb587/scratchpad/c.tsv 2>/private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm/6eafd9ae-1b85-414c-a034-f8d248eeb587/scratchpad/c.err
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2075.31M  free = 996.69M  (encrypted)
memory: System-wide memory free percentage: 67%
prompts: data/prefill_prompts.txt 0-1, 4 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **3.10** | 16.46 | 8 | 30204 | 50.8 | 13.6 | 1234 | 2075 | 0 |
| 2 | `hybrid --pin --no-offload` | **3.06** | 12.91 | 8 | 29027 | 50.7 | 19.0 | 1100 | 2067 | 0 |
| 3 | `hybrid --pin --gpu` | **2.47** | 19.44 | 8 | 30409 | 50.6 | 12.7 | 1360 | 2051 | 0 |
| 4 | `hybrid --pin` | **3.09** | 16.84 | 8 | 29701 | 50.7 | 12.9 | 1260 | 2051 | 0 |
| 5 | `hybrid --pin --no-offload` | **3.04** | 12.95 | 8 | 28826 | 50.6 | 18.6 | 1110 | 2051 | 0 |
| 6 | `hybrid --pin --gpu` | **2.54** | 19.85 | 8 | 29056 | 50.5 | 12.3 | 1424 | 2043 | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | 0 | 127 | 12.5 | **10.15** | 14.0 | 1.12 | 0.8 | 13.6 | 3.6 (29%) | 14 |
| 1 | `hybrid --pin` | 1 | 512 | 26.3 | **19.47** | 29.4 | 1.12 | 1.0 | 28.8 | 7.2 (27%) | 14 |
| 2 | `hybrid --pin --no-offload` | 0 | 127 | 12.0 | **10.61** | 13.8 | 1.16 | 2.1 | 13.5 | 4.8 (40%) | 13 |
| 2 | `hybrid --pin --no-offload` | 1 | 512 | 37.5 | **13.64** | 29.4 | 0.78 | 2.7 | 28.8 | 11.6 (31%) | 13 |
| 3 | `hybrid --pin --gpu` | 0 | 127 | 11.0 | **11.58** | 13.9 | 1.26 | 0.6 | 13.5 | 3.3 (30%) | 51 |
| 3 | `hybrid --pin --gpu` | 1 | 512 | 21.9 | **23.38** | 29.4 | 1.34 | 0.6 | 28.8 | 6.7 (30%) | 51 |
| 4 | `hybrid --pin` | 0 | 127 | 12.1 | **10.49** | 14.0 | 1.15 | 0.9 | 13.6 | 3.2 (27%) | 14 |
| 4 | `hybrid --pin` | 1 | 512 | 25.8 | **19.81** | 29.4 | 1.14 | 1.0 | 28.8 | 7.0 (27%) | 14 |
| 5 | `hybrid --pin --no-offload` | 0 | 127 | 12.0 | **10.59** | 13.8 | 1.15 | 2.1 | 13.4 | 4.6 (39%) | 13 |
| 5 | `hybrid --pin --no-offload` | 1 | 512 | 37.4 | **13.70** | 29.3 | 0.78 | 2.7 | 28.8 | 11.5 (31%) | 13 |
| 6 | `hybrid --pin --gpu` | 0 | 127 | 10.3 | **12.37** | 13.7 | 1.34 | 0.6 | 13.4 | 3.0 (30%) | 54 |
| 6 | `hybrid --pin --gpu` | 1 | 512 | 21.9 | **23.36** | 29.3 | 1.34 | 0.5 | 28.8 | 6.8 (31%) | 54 |
