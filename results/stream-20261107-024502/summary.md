# stream-20261107-024502

date: 2026-11-07 02:45:02 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch --greedy hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2 hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --verify-pread
lock: waited 103 s, held by: pid 26122, since 2026-11-07 02:43:06, zsh -c sleep 75; GGML_THREAD_PROF=1 build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch --rs-view --tpool 50 -n 300 --prompts 1-1 -o results/g11c-20261107-024306/floor.tsv > results/g11c-20261107-024306/floor.json 2> results/g11c-20261107-024306/floor.stderr; echo exit $?
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork e70da5b0b 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1916.88M  free = 1155.12M  (encrypted)
memory: System-wide memory free percentage: 75%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 35% of a core > 30% (caveman-proxy 13, 2.1.319 11, NeptuneOneWallpa 6, VTDecoderXPCServ 3, 2.1.319 2)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | **4.17** | 5.29 | 144 | 19709 | 40.6 | 9.7 | 1257 | 1917 | 0 | 1.3 | 8.0 | 13.6 | – | 0 |
| 2 | hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 | – | – | – | – | – | – | – | – | – | – | – | – | – | 1 |
| 3 | hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 2 | – | – | – | – | – | – | – | – | – | – | – | – | – | 1 |
| 4 | hybrid --pin --no-expert-prefetch --greedy --mtp mtp-head.gguf --draft 1 --verify-pread | – | – | – | – | – | – | – | – | – | – | – | – | – | 1 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | 1 | 37 | 8.4 | **4.42** | 10.2 | 1.22 | 0.8 | 9.9 | 2.0 (24%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | 2 | 40 | 8.4 | **4.76** | 9.8 | 1.17 | 0.8 | 9.5 | 2.2 (27%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | 3 | 66 | 10.2 | **6.45** | 12.1 | 1.18 | 0.8 | 11.8 | 2.8 (27%) | 13 |
