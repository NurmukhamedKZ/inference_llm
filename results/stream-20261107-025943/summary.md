# stream-20261107-025943

date: 2026-11-07 02:59:43 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon
lock: waited 796 s, held by: pid 28838, since 2026-11-07 02:46:25, zsh results/d1-floor-20261107/run.sh results/d1-floor-20261107
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 664cb6500 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1916.88M  free = 1155.12M  (encrypted)
memory: System-wide memory free percentage: 76%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 82% of a core > 30% (cmux 53, 2.1.319 14, Finder 5, caveman-proxy 5, NeptuneOneWallpa 5)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **4.17** | 4.54 | 64 | 20046 | 28.9 | 7.7 | 1236 | 1917 | 0 | 0.9 | 8.0 | 13.8 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **3.92** | 4.47 | 64 | 20318 | 28.6 | 7.3 | 1225 | 1917 | 0 | 1.3 | 8.0 | 13.8 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | **4.41** | 4.48 | 64 | 19233 | 28.8 | 8.1 | 1228 | 1917 | 0 | 1.2 | 7.9 | 13.6 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | **4.16** | 4.66 | 64 | 19701 | 28.6 | 6.5 | 1236 | 1917 | 0 | 0.8 | 7.9 | 13.8 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **4.22** | 4.54 | 64 | 19564 | 28.6 | 6.4 | 1236 | 1917 | 0 | 0.8 | 7.9 | 13.8 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | **4.50** | 4.59 | 64 | 19027 | 28.7 | 6.3 | 1278 | 1917 | 0 | 0.9 | 7.9 | 13.8 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.8 | **4.23** | 10.1 | 1.16 | 0.7 | 9.9 | 2.7 (31%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.2 | **4.87** | 9.8 | 1.19 | 0.8 | 9.5 | 2.3 (28%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 8.7 | **4.24** | 10.1 | 1.16 | 1.1 | 9.8 | 2.5 (29%) | 13 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 8.5 | **4.72** | 9.8 | 1.15 | 1.2 | 9.5 | 2.4 (28%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 1 | 37 | 8.8 | **4.23** | 10.2 | 1.16 | 1.1 | 9.9 | 2.6 (30%) | 13 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 2 | 40 | 8.4 | **4.74** | 9.8 | 1.16 | 1.1 | 9.6 | 2.5 (30%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.4 | **4.43** | 10.1 | 1.21 | 0.8 | 9.8 | 2.1 (25%) | 13 |
| 4 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.2 | **4.91** | 9.8 | 1.20 | 0.8 | 9.5 | 2.3 (28%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 8.6 | **4.31** | 10.1 | 1.18 | 1.1 | 9.8 | 2.0 (23%) | 13 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 8.4 | **4.78** | 9.8 | 1.17 | 1.2 | 9.5 | 2.2 (27%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 1 | 37 | 8.5 | **4.35** | 10.1 | 1.19 | 1.1 | 9.8 | 2.1 (24%) | 13 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 2 | 40 | 8.3 | **4.83** | 9.8 | 1.19 | 1.2 | 9.6 | 2.1 (26%) | 13 |
