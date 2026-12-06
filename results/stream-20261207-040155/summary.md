# stream-20261207-040155

date: 2026-12-07 04:01:55 +0500
command: ./bench_stream.sh models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf 8 1-1 -- hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --batch 8448 observe --fixed --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --batch 8448 hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --batch 8448 --ubatch 512
lock: waited 0 s
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 917435371 0 local changes)
power: 'AC Power'
swap: total = 4096.00M  used = 2783.69M  free = 1312.31M  (encrypted)
memory: System-wide memory free percentage: 67%
prompts: data/long_prompts.txt 1-1, 8 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --batch 8448` | **5.95** | 78.07 | 8 | 11746 | 73.0 | 19.8 | 757 | 2784 | 0 | 3.2 | 7.8 | 8.7 | – | 0 |
| 2 | `observe --fixed --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --batch 8448` | **8.21** | 124.25 | 8 | 32 | 0.0 | 0.0 | 21 | 2784 | 0 | 0.4 | 7.7 | 6.8 | – | 0 |
| 3 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --batch 8448 --ubatch 512` | **6.01** | 38.40 | 8 | 10063 | 236.0 | 52.9 | 1069 | 2760 | 0 | 4.2 | 5.8 | 10.1 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --batch 8448` | 1 | 8197 | 105.0 | **78.07** | 70.8 | 0.67 | 1.5 | 68.1 | 18.7 (18%) | 75 |
| 2 | `observe --fixed --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --batch 8448` | 1 | 8197 | 66.0 | **124.25** | 1.2 | 0.02 | 2.4 | 0.0 | 0.0 (0%) | 86 |
| 3 | `hybrid --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512 --pin --batch 8448 --ubatch 512` | 1 | 8197 | 213.5 | **38.40** | 235.4 | 1.10 | 0.9 | 231.2 | 51.8 (24%) | 73 |
