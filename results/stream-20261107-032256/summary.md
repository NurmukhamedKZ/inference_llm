# stream-20261107-032256

date: 2026-11-07 03:22:56 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view hybrid --pin --no-expert-prefetch --tpool 0 hybrid --pin --no-expert-prefetch --tpool 50 hybrid --pin --no-expert-prefetch --bf16-neon hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view hybrid --pin --no-expert-prefetch --tpool 0 hybrid --pin --no-expert-prefetch --tpool 50 hybrid --pin --no-expert-prefetch --bf16-neon
lock: waited 300 s, held by: pid 53814, since 2026-11-07 03:17:31, zsh ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch --greedy hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --head-offload hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 664cb6500 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1900.88M  free = 1171.12M  (encrypted)
memory: System-wide memory free percentage: 75%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 107% of a core > 30% (cmux 67, 2.1.319 18, Finder 7, caveman-proxy 6, coreaudiod 6, mediaremoted 2)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **2.83** | 0.19 | 64 | 19559 | 28.9 | 7.9 | 928 | 1901 | 0 | 1.7 | 7.4 | 13.7 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view` | **0.06** | 0.10 | 64 | 21323 | 28.8 | 8.3 | 932 | 1877 | 0 | 2.2 | 7.7 | 13.9 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --tpool 0` | **0.07** | 3.11 | 64 | 21778 | 28.8 | 8.8 | 938 | 1853 | 0 | 2.2 | 7.5 | 13.5 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --tpool 50` | **2.55** | 3.69 | 64 | 21116 | 28.8 | 7.2 | 961 | 1845 | 0 | 1.4 | 7.6 | 13.4 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --bf16-neon` | **0.07** | 0.12 | 64 | 20293 | 29.0 | 7.7 | 965 | 1845 | 0 | 1.9 | 7.7 | 13.2 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch` | **0.04** | 4.12 | 64 | 20515 | 28.8 | 7.5 | 962 | 1845 | 0 | 1.7 | 7.4 | 13.5 | – | 0 |
| 7 | `hybrid --pin --no-expert-prefetch --rs-view` | **2.71** | 0.09 | 64 | 19632 | 28.7 | 7.1 | 1030 | 1837 | 0 | 1.7 | 7.4 | 13.4 | – | 0 |
| 8 | `hybrid --pin --no-expert-prefetch --tpool 0` | **0.04** | 0.14 | 64 | 21188 | 28.8 | 7.7 | 962 | 1837 | 0 | 2.0 | 7.6 | 13.6 | – | 0 |
| 9 | `hybrid --pin --no-expert-prefetch --tpool 50` | **0.07** | 3.46 | 64 | 21766 | 28.9 | 7.7 | 894 | 1821 | 0 | 2.6 | 7.5 | 13.2 | – | 0 |
| 10 | `hybrid --pin --no-expert-prefetch --bf16-neon` | **2.43** | 4.05 | 64 | 20633 | 28.9 | 7.1 | 973 | 1813 | 0 | 1.9 | 7.9 | 13.4 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 390.1 | **0.09** | 10.2 | 0.03 | 0.0 | 9.9 | 3.0 (1%) | 0 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.9 | **4.47** | 9.8 | 1.10 | 0.8 | 9.5 | 1.9 (21%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view` | 1 | 37 | 736.9 | **0.05** | 10.2 | 0.01 | 0.0 | 9.9 | 2.8 (0%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view` | 2 | 40 | 11.2 | **3.56** | 9.9 | 0.88 | 1.0 | 9.6 | 2.7 (24%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --tpool 0` | 1 | 37 | 15.0 | **2.46** | 10.2 | 0.68 | 0.8 | 9.9 | 3.3 (22%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --tpool 0` | 2 | 40 | 9.7 | **4.11** | 9.9 | 1.01 | 0.9 | 9.6 | 2.5 (26%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --tpool 50` | 1 | 37 | 10.5 | **3.52** | 10.2 | 0.97 | 1.2 | 9.9 | 2.4 (23%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --tpool 50` | 2 | 40 | 10.4 | **3.86** | 9.8 | 0.95 | 1.3 | 9.6 | 2.2 (22%) | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 1 | 37 | 400.9 | **0.09** | 10.3 | 0.03 | 0.0 | 10.0 | 2.6 (1%) | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 2 | 40 | 234.5 | **0.17** | 9.9 | 0.04 | 0.0 | 9.6 | 2.4 (1%) | 0 |
| 6 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 9.3 | **4.00** | 10.2 | 1.10 | 0.8 | 9.9 | 2.3 (25%) | 0 |
| 6 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 9.4 | **4.25** | 9.9 | 1.05 | 0.8 | 9.6 | 2.2 (23%) | 0 |
| 7 | `hybrid --pin --no-expert-prefetch --rs-view` | 1 | 37 | 9.0 | **4.11** | 10.2 | 1.13 | 0.8 | 9.9 | 2.4 (27%) | 0 |
| 7 | `hybrid --pin --no-expert-prefetch --rs-view` | 2 | 40 | 851.7 | **0.05** | 9.8 | 0.01 | 0.0 | 9.6 | 2.1 (0%) | 0 |
| 8 | `hybrid --pin --no-expert-prefetch --tpool 0` | 1 | 37 | 9.8 | **3.79** | 10.2 | 1.04 | 0.9 | 9.9 | 2.6 (27%) | 0 |
| 8 | `hybrid --pin --no-expert-prefetch --tpool 0` | 2 | 40 | 537.9 | **0.07** | 9.8 | 0.02 | 0.0 | 9.6 | 2.2 (0%) | 0 |
| 9 | `hybrid --pin --no-expert-prefetch --tpool 50` | 1 | 37 | 11.5 | **3.22** | 10.2 | 0.89 | 1.3 | 9.9 | 2.7 (23%) | 0 |
| 9 | `hybrid --pin --no-expert-prefetch --tpool 50` | 2 | 40 | 10.8 | **3.71** | 9.9 | 0.92 | 1.3 | 9.6 | 1.8 (17%) | 0 |
| 10 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 1 | 37 | 9.8 | **3.76** | 10.3 | 1.04 | 0.8 | 9.9 | 2.3 (23%) | 0 |
| 10 | `hybrid --pin --no-expert-prefetch --bf16-neon` | 2 | 40 | 9.2 | **4.35** | 10.0 | 1.09 | 0.8 | 9.7 | 2.3 (25%) | 0 |
