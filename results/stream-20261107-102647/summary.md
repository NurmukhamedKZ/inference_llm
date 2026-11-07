# stream-20261107-102647

date: 2026-11-07 10:26:47 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon
lock: waited 2298 s, held by: pid 54714, since 2026-11-07 09:46:01, zsh /private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-G16-pe-cores/4e213dc3-abfa-4cf8-892a-69ccf11e0df5/scratchpad/gate.sh
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork c68618a25 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1756.88M  free = 1315.12M  (encrypted)
memory: System-wide memory free percentage: 83%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 40% of a core > 30% (cmux 13, launchd 12, 2.1.319 8, Finder 5, caveman-proxy 3)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **4.26** | 4.72 | 64 | 19280 | 29.0 | 7.8 | 1297 | 1757 | 0 | 0.7 | 7.8 | 13.7 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | **4.42** | 4.40 | 64 | 19570 | 28.8 | 7.9 | 1273 | 1757 | 0 | 1.0 | 7.7 | 13.9 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch` | **4.15** | 4.46 | 64 | 19472 | 28.6 | 7.6 | 1229 | 1757 | 0 | 0.9 | 7.7 | 13.9 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | **4.21** | 4.48 | 64 | 18895 | 28.7 | 7.6 | 1211 | 1757 | 0 | 1.0 | 7.7 | 13.9 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.3 | **4.44** | 10.1 | 1.22 | 0.8 | 9.9 | 2.4 (29%) | 4 |
| 1 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.0 | **5.01** | 9.8 | 1.22 | 0.8 | 9.5 | 2.3 (29%) | 4 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 1 | 37 | 9.0 | **4.12** | 10.1 | 1.13 | 1.2 | 9.9 | 2.8 (31%) | 6 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 2 | 40 | 8.5 | **4.69** | 9.9 | 1.16 | 1.2 | 9.7 | 2.7 (32%) | 6 |
| 3 | `hybrid --pin --no-expert-prefetch` | 1 | 37 | 8.9 | **4.15** | 10.1 | 1.13 | 0.8 | 9.9 | 3.0 (33%) | 4 |
| 3 | `hybrid --pin --no-expert-prefetch` | 2 | 40 | 8.3 | **4.80** | 9.8 | 1.17 | 0.8 | 9.5 | 2.2 (27%) | 4 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 1 | 37 | 8.5 | **4.34** | 10.1 | 1.18 | 1.1 | 9.8 | 2.3 (27%) | 4 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --bf16-neon` | 2 | 40 | 8.6 | **4.63** | 9.8 | 1.13 | 1.2 | 9.6 | 2.8 (32%) | 4 |
