# stream-20261107-031731

date: 2026-11-07 03:17:31 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch --greedy hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --head-offload hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2
lock: waited 337 s, held by: pid 47285, since 2026-11-07 03:10:03, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork e70da5b0b 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1908.88M  free = 1163.12M  (encrypted)
memory: System-wide memory free percentage: 73%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 103% of a core > 30% (cmux 65, 2.1.319 14, caveman-proxy 11, Finder 7, NeptuneOneWallpa 6)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | **4.00** | 5.18 | 144 | 19712 | 40.6 | 10.6 | 1194 | 1909 | 0 | 1.5 | 8.0 | 13.7 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1` | **3.71** | 4.92 | 144 | 23837 | 45.4 | 10.3 | 1294 | 1909 | 0 | 2.8 | 8.0 | 13.7 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --head-offload` | **3.49** | 4.70 | 144 | 26386 | 45.8 | 11.0 | 1339 | 1909 | 0 | 3.2 | 9.0 | 12.9 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2` | **3.55** | 5.01 | 144 | 24207 | 45.3 | 11.1 | 1315 | 1909 | 0 | 3.3 | 7.9 | 13.9 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | 1 | 37 | 8.4 | **4.41** | 10.1 | 1.21 | 0.8 | 9.8 | 1.9 (23%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | 2 | 40 | 9.1 | **4.38** | 9.9 | 1.08 | 0.8 | 9.6 | 2.9 (32%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | 3 | 66 | 10.1 | **6.53** | 12.1 | 1.19 | 0.8 | 11.7 | 3.1 (31%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1` | 1 | 36 | 9.2 | **3.93** | 11.4 | 1.24 | 0.8 | 11.1 | 2.8 (30%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1` | 2 | 39 | 8.6 | **4.56** | 10.9 | 1.27 | 0.8 | 10.6 | 2.3 (27%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1` | 3 | 65 | 10.7 | **6.06** | 13.6 | 1.27 | 0.8 | 13.2 | 2.7 (25%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --head-offload` | 1 | 36 | 9.3 | **3.87** | 11.5 | 1.24 | 0.8 | 11.2 | 2.4 (26%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --head-offload` | 2 | 39 | 9.0 | **4.33** | 11.1 | 1.23 | 0.8 | 10.7 | 2.3 (25%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --head-offload` | 3 | 65 | 11.5 | **5.65** | 13.9 | 1.21 | 0.8 | 13.4 | 3.5 (31%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2` | 1 | 36 | 8.9 | **4.07** | 11.4 | 1.29 | 0.8 | 11.1 | 2.5 (28%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2` | 2 | 39 | 8.4 | **4.66** | 10.8 | 1.29 | 0.8 | 10.6 | 2.2 (26%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2` | 3 | 65 | 10.7 | **6.08** | 13.5 | 1.26 | 0.8 | 13.2 | 3.4 (32%) | 0 |
