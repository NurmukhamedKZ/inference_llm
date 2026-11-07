# stream-20261107-024134

date: 2026-11-07 02:41:34 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 48 1-3 -- hybrid --pin --no-expert-prefetch --greedy hybrid --pin --no-expert-prefetch --greedy --mtp models/MTP/mtp-Qwen3.8-Flash-Next-shared-Q8_0.gguf --draft 1 hybrid --pin --no-expert-prefetch --greedy --mtp models/MTP/mtp-Qwen3.8-Flash-Next-shared-Q8_0.gguf --draft 2 hybrid --pin --no-expert-prefetch --greedy --mtp models/MTP/mtp-Qwen3.8-Flash-Next-shared-Q8_0.gguf --draft 1 --verify-pread
lock: waited 652 s, held by: pid 19127, since 2026-11-07 02:28:07, zsh results/g11b-20261107-022806/run.sh
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork e70da5b0b 0 local changes)
power: 'AC Power'
swap: total = 3072.00M  used = 1916.88M  free = 1155.12M  (encrypted)
memory: System-wide memory free percentage: 77%
prompts: data/trace_prompts.txt 1-3, 48 generated tokens each, 1 warmup prompt per mode

**Warning, dirty run** — before: foreign CPU 31% of a core > 30% (airportd 9, NeptuneOneWallpa 6, Finder 6, sysmond 5, 2.1.319 5)

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | **4.20** | 5.30 | 144 | 19883 | 40.8 | 10.4 | 1238 | 1917 | 0 | 1.6 | 7.9 | 13.6 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | 1 | 37 | 8.4 | **4.39** | 10.2 | 1.21 | 0.8 | 9.9 | 2.3 (27%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | 2 | 40 | 8.2 | **4.86** | 9.8 | 1.19 | 0.8 | 9.6 | 2.2 (27%) | 13 |
| 1 | `hybrid --pin --no-expert-prefetch --greedy` | 3 | 66 | 10.3 | **6.40** | 12.1 | 1.18 | 0.8 | 11.8 | 3.0 (29%) | 13 |
