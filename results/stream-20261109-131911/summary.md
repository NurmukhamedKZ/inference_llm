# stream-20261109-131911

date: 2026-11-09 13:19:11 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 7d4acd7c8 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2169.56M  free = 902.44M  (encrypted)
memory: System-wide memory free percentage: 75%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 38% of a core > 30% (launchd 25, 2.1.319 6, coreaudiod 3, 2.1.319 2, cmux 2)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | **4.52** | 5.11 | 144 | 17593 | 41.4 | 11.2 | 1221 | 2170 | 0 | 1.6 | 10.1 | 14.6 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 37 | 8.3 | **4.44** | 10.4 | 1.24 | 0.6 | 10.1 | 2.3 (28%) | 3 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 40 | 8.8 | **4.55** | 9.9 | 1.13 | 0.6 | 9.7 | 2.7 (31%) | 3 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512` | 3 | 66 | 10.8 | **6.09** | 12.3 | 1.14 | 0.6 | 12.0 | 3.1 (29%) | 3 |
