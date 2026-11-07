# stream-20261107-031003

date: 2026-11-07 03:10:03 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon
lock: waited 128 s, held by: pid 35465, since 2026-11-07 03:04:08, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch --greedy hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2 hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --verify-pread
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 664cb6500 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1916.88M  free = 1155.12M  (encrypted)
memory: System-wide memory free percentage: 72%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 108% of a core > 30% (cmux 70, 2.1.319 19, Finder 7, caveman-proxy 6, NeptuneOneWallpa 6)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **4.24** | 5.37 | 144 | 18902 | 40.5 | 10.0 | 1249 | 1917 | 0 | 1.1 | 8.0 | 13.7 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **3.97** | 5.18 | 144 | 19135 | 40.5 | 9.2 | 1190 | 1909 | 0 | 1.9 | 7.9 | 13.8 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | **4.06** | 5.25 | 144 | 18252 | 40.4 | 8.3 | 1168 | 1909 | 0 | 2.4 | 7.9 | 13.8 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | **4.27** | 5.32 | 144 | 18504 | 40.4 | 9.4 | 1199 | 1909 | 0 | 1.3 | 8.0 | 13.9 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **3.91** | 5.31 | 144 | 18152 | 40.4 | 8.6 | 1142 | 1909 | 0 | 2.1 | 8.0 | 13.9 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | **4.03** | 5.34 | 144 | 18252 | 40.4 | 8.8 | 1190 | 1909 | 0 | 2.3 | 7.9 | 13.9 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.5 | **4.33** | 10.2 | 1.19 | 0.8 | 9.9 | 2.3 (27%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 7.9 | **5.03** | 9.8 | 1.23 | 0.8 | 9.5 | 2.0 (25%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 10.1 | **6.51** | 12.0 | 1.18 | 0.8 | 11.7 | 2.8 (27%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 9.0 | **4.12** | 10.1 | 1.12 | 1.2 | 9.8 | 2.3 (26%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 8.5 | **4.71** | 9.8 | 1.15 | 1.2 | 9.5 | 2.1 (25%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 3 | 66 | 10.1 | **6.52** | 12.1 | 1.19 | 1.2 | 11.7 | 2.6 (25%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 1 | 37 | 8.5 | **4.36** | 10.1 | 1.19 | 1.1 | 9.8 | 1.8 (21%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 2 | 40 | 8.4 | **4.73** | 9.7 | 1.15 | 1.1 | 9.4 | 1.9 (23%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 3 | 66 | 10.3 | **6.41** | 12.0 | 1.17 | 1.1 | 11.7 | 2.3 (23%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.7 | **4.24** | 10.1 | 1.16 | 0.8 | 9.8 | 2.4 (27%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.3 | **4.83** | 9.8 | 1.18 | 0.8 | 9.5 | 2.0 (24%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 9.9 | **6.68** | 12.0 | 1.22 | 0.8 | 11.7 | 2.4 (24%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 8.3 | **4.43** | 10.1 | 1.21 | 1.2 | 9.8 | 2.0 (25%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 8.5 | **4.73** | 9.8 | 1.16 | 1.2 | 9.5 | 2.0 (24%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 3 | 66 | 10.1 | **6.50** | 12.0 | 1.18 | 1.1 | 11.7 | 2.4 (24%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 1 | 37 | 8.5 | **4.34** | 10.1 | 1.18 | 1.2 | 9.8 | 2.1 (25%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 2 | 40 | 8.1 | **4.93** | 9.7 | 1.19 | 1.2 | 9.4 | 1.5 (19%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 3 | 66 | 10.1 | **6.52** | 12.0 | 1.18 | 1.2 | 11.7 | 2.7 (27%) | 13 |
