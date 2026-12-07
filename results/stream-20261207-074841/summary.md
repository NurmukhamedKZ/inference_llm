# stream-20261207-074841

date: 2026-12-07 07:48:41 +0500
command: ./bench_stream.sh models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf 96 1-3 -- hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.95 hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.9 hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.8
lock: waited 2640 s, held by: pid 28313, since 2026-12-07 07:04:21, zsh ./bench_server.sh models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf 256 1-3 -- LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 2048 LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 2048 LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 4096 LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -b 8192 -ub 8192
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 917435371 1 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2004.19M  free = 1067.81M  (encrypted)
memory: System-wide memory free percentage: 66%
prompts: data/trace_prompts.txt 1-3, 96 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 58% of a core > 30% (cmux 28, 2.1.337 11, Finder 8, 2.1.337 6, cloudd 2, coreaudiod 2)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon` | **10.24** | 11.06 | 288 | 3996 | 22.4 | 3.9 | 865 | 2004 | 0 | 0.8 | 4.7 | 10.8 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.95` | **10.51** | 10.69 | 288 | 3746 | 23.0 | 3.5 | 844 | 2004 | 0 | 0.5 | 4.8 | 10.8 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.9` | **10.94** | 11.71 | 288 | 3123 | 20.2 | 3.2 | 775 | 2004 | 0 | 0.5 | 4.7 | 10.9 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.8` | **11.47** | 13.48 | 288 | 2479 | 16.2 | 2.3 | 616 | 2004 | 0 | 0.4 | 4.7 | 10.9 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon` | 1 | 48 | 4.7 | **10.17** | 5.3 | 1.13 | 0.9 | 5.3 | 0.8 (17%) | 0 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon` | 2 | 51 | 5.2 | **9.74** | 5.6 | 1.08 | 0.9 | 5.6 | 0.9 (18%) | 0 |
| 1 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon` | 3 | 77 | 6.0 | **12.91** | 6.5 | 1.09 | 1.0 | 6.5 | 1.5 (25%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.95` | 1 | 48 | 5.1 | **9.33** | 5.6 | 1.09 | 0.9 | 5.5 | 1.0 (18%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.95` | 2 | 51 | 5.1 | **10.09** | 5.6 | 1.10 | 1.0 | 5.6 | 1.0 (19%) | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.95` | 3 | 77 | 6.3 | **12.28** | 6.6 | 1.06 | 0.9 | 6.6 | 1.0 (16%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.9` | 1 | 48 | 4.6 | **10.32** | 4.7 | 1.02 | 0.9 | 4.8 | 0.8 (18%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.9` | 2 | 51 | 4.6 | **11.06** | 4.6 | 0.99 | 1.0 | 4.6 | 0.6 (12%) | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.9` | 3 | 77 | 5.8 | **13.35** | 6.1 | 1.05 | 1.0 | 6.1 | 1.2 (20%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.8` | 1 | 48 | 3.6 | **13.37** | 2.4 | 0.66 | 1.0 | 2.7 | 0.3 (8%) | 28 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.8` | 2 | 51 | 4.4 | **11.55** | 4.3 | 0.98 | 1.0 | 4.4 | 0.8 (19%) | 28 |
| 4 | `hybrid --pin --no-expert-prefetch --ecores 4 --bf16-neon --q1 0.8` | 3 | 77 | 5.0 | **15.26** | 4.7 | 0.93 | 1.0 | 4.8 | 0.7 (14%) | 28 |
