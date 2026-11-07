# stream-20261107-030408

date: 2026-11-07 03:04:08 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch --greedy hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2 hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --verify-pread
lock: waited 183 s, held by: pid 29756, since 2026-11-07 02:59:43, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork e70da5b0b 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1916.88M  free = 1155.12M  (encrypted)
memory: System-wide memory free percentage: 73%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | **4.17** | 5.29 | 144 | 19332 | 40.3 | 9.5 | 1243 | 1917 | 0 | 1.4 | 7.9 | 13.8 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1` | **3.26** | 4.43 | 144 | 28753 | 45.9 | 12.9 | 1380 | 1917 | 0 | 4.7 | 9.1 | 12.8 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2` | **3.13** | 4.35 | 144 | 30421 | 46.0 | 12.7 | 1421 | 1917 | 0 | 4.5 | 9.2 | 12.6 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --verify-pread` | **2.69** | 4.70 | 144 | 1015 | 116.3 | 18.2 | 1185 | 1917 | 0 | 3.3 | 9.0 | 12.8 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | 1 | 37 | 8.6 | **4.29** | 10.1 | 1.17 | 0.7 | 9.8 | 2.8 (32%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | 2 | 40 | 8.2 | **4.86** | 9.8 | 1.19 | 0.8 | 9.5 | 2.0 (25%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | 3 | 66 | 10.2 | **6.48** | 12.0 | 1.18 | 0.8 | 11.7 | 2.7 (27%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1` | 1 | 36 | 9.8 | **3.67** | 11.5 | 1.18 | 0.7 | 11.2 | 3.2 (32%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1` | 2 | 39 | 9.7 | **4.01** | 11.1 | 1.14 | 0.8 | 10.8 | 3.3 (34%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1` | 3 | 65 | 12.1 | **5.39** | 14.0 | 1.16 | 0.8 | 13.4 | 3.9 (32%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2` | 1 | 36 | 10.2 | **3.53** | 11.8 | 1.16 | 0.7 | 11.2 | 3.0 (29%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2` | 2 | 39 | 10.3 | **3.80** | 11.4 | 1.12 | 0.7 | 10.8 | 2.9 (28%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2` | 3 | 65 | 11.7 | **5.53** | 14.0 | 1.19 | 0.8 | 13.4 | 3.6 (31%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --verify-pread` | 1 | 36 | 9.2 | **3.92** | 11.5 | 1.25 | 0.8 | 11.2 | 2.7 (29%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --verify-pread` | 2 | 39 | 9.3 | **4.18** | 11.2 | 1.20 | 0.8 | 10.7 | 2.1 (22%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --verify-pread` | 3 | 65 | 11.3 | **5.76** | 13.8 | 1.22 | 0.8 | 13.3 | 3.1 (27%) | 13 |
