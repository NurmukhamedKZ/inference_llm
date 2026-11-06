# stream-20261106-190937

date: 2026-11-06 19:09:37 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin hybrid --pin --by-matrix observe --pin --fixed observe --gpu --pin --fixed observe --gpu --pin --fixed --moe-cache 2000 hybrid --pin hybrid --pin --by-matrix
lock: waited 128 s, held by: pid 54721, since 2026-11-06 19:07:02, zsh -c build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -p data/trace_prompts.txt --mode hybrid --pin -n 8 --prompts 1-1 -o /private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-A6-A5-long-prefill/1a22e7f9-e325-4dfc-b783-73fe0782bde8/scratchpad/smoke.tsv 2>/private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-A6-A5-long-prefill/1a22e7f9-e325-4dfc-b783-73fe0782bde8/scratchpad/smoke.err; build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf --mode hybrid --pin --ppl data/quality.txt --chunks 1 2>/private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-A6-A5-long-prefill/1a22e7f9-e325-4dfc-b783-73fe0782bde8/scratchpad/ppl1.err; build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf --mode hybrid --pin --layer-read 0.3 --ppl data/quality.txt --chunks 1 2>/private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-A6-A5-long-prefill/1a22e7f9-e325-4dfc-b783-73fe0782bde8/scratchpad/ppl2.err
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork cd959bae9 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1859.38M  free = 1212.62M  (encrypted)
memory: System-wide memory free percentage: 73%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **4.13** | 5.46 | 144 | 19032 | 40.6 | 11.0 | 1342 | 1859 | 0 | 1.8 | 7.4 | – | 0 |
| 2 | `hybrid --pin --by-matrix` | **4.03** | 5.41 | 144 | 19827 | 40.9 | 9.4 | 1354 | 1811 | 0 | 2.3 | 7.6 | – | 0 |
| 3 | `observe --pin --fixed` | **6.30** | 28.89 | 144 | 1 | 0.0 | 0.0 | 367 | 1811 | 0 | 0.4 | 9.1 | – | 0 |
| 4 | `observe --gpu --pin --fixed` | **7.30** | 68.00 | 144 | 0 | 0.0 | 0.0 | 1587 | 1787 | 0 | 0.2 | 7.9 | – | 0 |
| 5 | `observe --gpu --pin --fixed --moe-cache 2000` | **9.09** | 80.55 | 144 | 0 | 0.0 | 0.0 | 1566 | 1787 | 0 | 0.3 | 10.0 | 99.60 | 0 |
| 6 | `hybrid --pin` | **3.76** | 5.12 | 144 | 21767 | 41.0 | 12.0 | 1333 | 1787 | 0 | 3.0 | 8.2 | – | 0 |
| 7 | `hybrid --pin --by-matrix` | **3.70** | 5.10 | 144 | 22508 | 41.2 | 11.8 | 1325 | 1731 | 0 | 2.3 | 7.8 | – | 0 |
