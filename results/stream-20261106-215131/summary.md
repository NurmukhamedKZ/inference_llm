# stream-20261106-215131

date: 2026-11-06 21:51:31 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 0-2 -- hybrid --pin hybrid --pin --offload-core
lock: waited 10 s, held by: pid 32841, since 2026-11-06 21:49:42, zsh -c cd llama.cpp && cmake --build build -j 8 --target llama-bench llama-perplexity llama-cli llama-completion llama-tokenize llama-server 2>&1 | grep -E ' error|Built target llama$'; cd .. && clang++ -std=c++17 -O2 -Wall -DACCELERATE_NEW_LAPACK stream_bench.cpp -framework Accelerate -Illama.cpp/include -Illama.cpp/ggml/include -Lllama.cpp/build/bin -lllama -lggml -lggml-base -Wl,-rpath,$PWD/llama.cpp/build/bin -o build/stream_bench && build/stream_bench --selftest && build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -p data/trace_prompts.txt --mode hybrid --pin -n 24 --prompts 1-1 -o /private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm/6eafd9ae-1b85-414c-a034-f8d248eeb587/scratchpad/f1.tsv 2>/dev/null | grep -o '"tg_tps":[0-9.]*'; build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -p data/trace_prompts.txt --mode hybrid --pin --no-expert-prefetch -n 24 --prompts 1-1 -o /private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm/6eafd9ae-1b85-414c-a034-f8d248eeb587/scratchpad/f2.tsv 2>/dev/null | grep -o '"tg_tps":[0-9.]*\|"load_s":[0-9.]*'; build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf --mode hybrid --pin --no-expert-prefetch --ppl data/quality.txt --chunks 1 2>/dev/null
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork eeb976f5a 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 2382.00M  free = 690.00M  (encrypted)
memory: System-wide memory free percentage: 71%
prompts: data/short_prompts.txt 0-2, 48 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | **3.00** | 4.03 | 97 | 17835 | 25.7 | 9.0 | 1082 | 2382 | 0 | 2.1 | 7.8 | 13.2 | – | 0 |
| 2 | `hybrid --pin --offload-core` | **2.83** | 3.85 | 97 | 20009 | 26.0 | 9.9 | 1125 | 2374 | 0 | 2.9 | 8.5 | 12.9 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin` | 0 | 25 | 6.6 | **3.77** | 6.9 | 1.04 | 2.3 | 6.8 | 2.7 (41%) | 0 |
| 1 | `hybrid --pin` | 1 | 20 | 4.9 | **4.12** | 6.3 | 1.30 | 2.1 | 6.2 | 2.0 (40%) | 0 |
| 1 | `hybrid --pin` | 2 | 27 | 6.4 | **4.24** | 6.8 | 1.07 | 2.4 | 6.7 | 2.3 (36%) | 0 |
| 2 | `hybrid --pin --offload-core` | 0 | 25 | 6.4 | **3.88** | 6.9 | 1.08 | 2.2 | 6.8 | 2.7 (42%) | 1 |
| 2 | `hybrid --pin --offload-core` | 1 | 20 | 5.3 | **3.76** | 6.4 | 1.20 | 2.1 | 6.3 | 2.3 (44%) | 1 |
| 2 | `hybrid --pin --offload-core` | 2 | 27 | 7.0 | **3.88** | 7.1 | 1.01 | 2.4 | 6.9 | 2.5 (36%) | 1 |
