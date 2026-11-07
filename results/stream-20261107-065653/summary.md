# stream-20261107-065653

date: 2026-11-07 06:56:53 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon
lock: waited 13819 s, held by: pid 35465, since 2026-11-07 03:04:08, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch --greedy hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2 hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --verify-pread
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 664cb6500 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1812.88M  free = 1259.12M  (encrypted)
memory: System-wide memory free percentage: 70%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 320% of a core > 30% (cmux 106, XProtectRemediat 90, XProtectRemediat 89, 2.1.319 16, caveman-proxy 11, Finder 7)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **2.32** | 4.00 | 144 | 21822 | 40.9 | 11.5 | 900 | 1813 | 0 | 3.9 | 7.6 | 12.9 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **2.44** | 3.80 | 144 | 20248 | 40.8 | 12.3 | 893 | 1813 | 0 | 4.8 | 7.7 | 13.2 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | **0.08** | 0.08 | 144 | 20650 | 40.7 | 910.1 | 888 | 1813 | 0 | 3.8 | 7.8 | 13.3 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | **0.16** | 4.71 | 144 | 20555 | 40.7 | 10.1 | 989 | 1805 | 0 | 3.1 | 8.0 | 13.4 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **3.84** | 5.27 | 144 | 20791 | 40.8 | 10.6 | 1232 | 1789 | 0 | 2.9 | 7.9 | 13.4 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | **4.08** | 5.04 | 144 | 20902 | 40.8 | 11.3 | 1250 | 1789 | 0 | 2.6 | 7.8 | 13.3 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 10.8 | **3.44** | 10.3 | 0.95 | 0.9 | 9.9 | 2.6 (24%) | 0 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 12.6 | **3.19** | 10.0 | 0.79 | 1.0 | 9.7 | 2.4 (19%) | 0 |
| 1 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 12.4 | **5.32** | 12.3 | 0.99 | 0.9 | 11.9 | 3.4 (28%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 12.1 | **3.06** | 10.3 | 0.85 | 1.3 | 9.9 | 3.0 (25%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 11.3 | **3.53** | 9.9 | 0.87 | 1.3 | 9.6 | 2.6 (23%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 3 | 66 | 14.2 | **4.64** | 12.1 | 0.85 | 1.3 | 11.8 | 3.6 (26%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 1 | 37 | 910.9 | **0.04** | 10.3 | 0.01 | 0.0 | 9.9 | 2.7 (0%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 2 | 40 | 857.9 | **0.05** | 9.8 | 0.01 | 0.0 | 9.5 | 2.4 (0%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 3 | 66 | 13.1 | **5.04** | 12.1 | 0.93 | 1.2 | 11.8 | 2.9 (22%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 9.9 | **3.75** | 10.2 | 1.04 | 0.9 | 9.9 | 2.2 (22%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 9.1 | **4.42** | 9.8 | 1.09 | 0.9 | 9.5 | 2.0 (22%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch` | 3 | 66 | 11.4 | **5.77** | 12.1 | 1.06 | 0.9 | 11.8 | 2.9 (25%) | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 8.4 | **4.41** | 10.2 | 1.21 | 1.1 | 9.9 | 2.4 (28%) | 12 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 8.5 | **4.70** | 9.9 | 1.16 | 1.2 | 9.6 | 2.5 (30%) | 12 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 3 | 66 | 10.2 | **6.44** | 12.1 | 1.18 | 1.1 | 11.8 | 3.1 (30%) | 12 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 1 | 37 | 9.1 | **4.06** | 10.2 | 1.12 | 1.2 | 9.9 | 3.0 (33%) | 3 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 2 | 40 | 8.7 | **4.58** | 9.8 | 1.12 | 1.2 | 9.5 | 2.8 (32%) | 3 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 3 | 66 | 10.5 | **6.26** | 12.1 | 1.15 | 1.2 | 11.8 | 3.0 (29%) | 3 |
