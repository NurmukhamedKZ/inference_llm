# stream-20261206-113918

date: 2026-12-06 11:39:18 +0500
command: ./bench_stream.sh models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf 32 1-2 -- none --offload-core none --offload-core --prefill-ctx --gen-ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 917435371 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2570.88M  free = 501.12M  (encrypted)
memory: System-wide memory free percentage: 66%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 85% of a core > 30% (plugin-container 34, cmux 13, coreaudiod 11, plugin-container 11, corespeechd 8, Firefox GPU Help 8)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `none --offload-core` | **2.08** | 2.32 | 64 | 13091 | 0.0 | 0.0 | 389 | 2571 | 0 | 2.6 | 6.0 | 6.1 | – | 0 |
| 2 | `none --offload-core --prefill-ctx --gen-ubatch 512` | **3.36** | 2.33 | 64 | 8988 | 0.0 | 0.0 | 395 | 2571 | 0 | 1.9 | 6.0 | 7.2 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `none --offload-core` | 1 | 48 | 21.3 | **2.25** | 8.5 | 0.40 | 0.2 | 0.0 | 0.0 (0%) | 11 |
| 1 | `none --offload-core` | 2 | 51 | 21.4 | **2.38** | 8.3 | 0.39 | 0.2 | 0.0 | 0.0 (0%) | 11 |
| 2 | `none --offload-core --prefill-ctx --gen-ubatch 512` | 1 | 48 | 20.5 | **2.34** | 8.0 | 0.39 | 0.2 | 0.0 | 0.0 (0%) | 12 |
| 2 | `none --offload-core --prefill-ctx --gen-ubatch 512` | 2 | 51 | 22.0 | **2.32** | 8.8 | 0.40 | 0.2 | 0.0 | 0.0 (0%) | 12 |
