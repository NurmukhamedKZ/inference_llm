# stream-20261106-212717

date: 2026-11-06 21:27:17 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --resident-first hybrid --pin --no-expert-prefetch hybrid --pin --no-expert-prefetch --resident-first
lock: waited 17 s, held by: pid 24106, since 2026-11-06 21:26:16, zsh -c GGML_SCHED_DEBUG=2 build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -p data/prefill_prompts.txt --mode hybrid --pin -n 1 --prompts 1-1 > /private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-A6-A5-long-prefill/1a22e7f9-e325-4dfc-b783-73fe0782bde8/scratchpad/dbg.json 2> /private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-A6-A5-long-prefill/1a22e7f9-e325-4dfc-b783-73fe0782bde8/scratchpad/dbg.err
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 1b948a456 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2321.94M  free = 750.06M  (encrypted)
memory: System-wide memory free percentage: 74%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch` | **3.49** | 4.95 | 144 | 19138 | 40.3 | 11.6 | 1080 | 2322 | 0 | 1.8 | 7.5 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --resident-first` | **3.35** | 5.29 | 144 | 18840 | 40.4 | 10.3 | 1073 | 2322 | 0 | 1.7 | 7.5 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch` | **3.76** | 5.24 | 144 | 18800 | 40.4 | 11.4 | 1150 | 2314 | 0 | 2.0 | 7.5 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --resident-first` | **3.52** | 5.34 | 144 | 18734 | 40.4 | 10.7 | 1119 | 2314 | 0 | 1.7 | 7.5 | – | 0 |
