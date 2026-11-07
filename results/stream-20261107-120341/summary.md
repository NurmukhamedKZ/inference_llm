# stream-20261107-120341

date: 2026-11-07 12:03:41 +0500
command: ./bench_stream.sh models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf 32 1-2 -- hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-mmid hybrid --pin --no-expert-prefetch --rs-view --tpool 50 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-mmid
lock: waited 39 s, held by: pid 11663, since 2026-11-07 12:03:02, zsh -c 
build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf --mode hybrid --pin --no-expert-prefetch --ppl data/quality.txt --chunks 1 > results/g12-smoke-20261107-115949/ppl.json 2> results/g12-smoke-20261107-115949/ppl.stderr; echo ppl exit $?
vm_stat | grep -E 'Swapouts' > results/g12-smoke-20261107-115949/vm_before
build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -p data/trace_prompts.txt --mode hybrid --pin --no-expert-prefetch -n 8 --prompts 1-1 --prefill-ctx --offload-core --gen-ubatch 512 -o results/g12-smoke-20261107-115949/g12.tsv > results/g12-smoke-20261107-115949/g12.json 2> results/g12-smoke-20261107-115949/g12.stderr; echo g12 exit $?
vm_stat | grep -E 'Swapouts' > results/g12-smoke-20261107-115949/vm_after
host: Mac16,13, Apple M4, 16 GB
binary: build/stream_bench (llama.cpp fork 45600a002 1 local changes)
power: 'AC Power'
swap: total = 4096.00M  used = 2792.81M  free = 1303.19M  (encrypted)
memory: System-wide memory free percentage: 75%
prompts: data/trace_prompts.txt 1-2, 32 generated tokens each, 1 warmup prompt per mode

| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **3.90** | 4.47 | 64 | 19898 | 28.6 | 7.2 | 1218 | 2793 | 0 | 1.1 | 7.7 | 13.9 | – | 0 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | **3.95** | 4.52 | 64 | 19327 | 28.6 | 7.2 | 1182 | 2793 | 0 | 1.2 | 7.7 | 13.8 | – | 0 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-mmid` | **3.80** | 4.60 | 64 | 21473 | 28.5 | 7.0 | 1237 | 2761 | 0 | 1.0 | 8.0 | 14.0 | – | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | **3.97** | 4.57 | 64 | 18830 | 28.5 | 7.1 | 1226 | 2745 | 0 | 0.9 | 7.6 | 13.9 | – | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | **3.69** | 4.33 | 64 | 18868 | 28.6 | 7.4 | 1122 | 2745 | 0 | 1.2 | 8.1 | 13.9 | – | 0 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-mmid` | **3.87** | 4.53 | 64 | 20984 | 28.5 | 7.0 | 1242 | 2745 | 0 | 0.8 | 8.0 | 14.0 | – | 0 |

| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 8.8 | **4.19** | 10.1 | 1.14 | 1.2 | 9.8 | 2.5 (28%) | 4 |
| 1 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 8.4 | **4.77** | 9.7 | 1.16 | 1.2 | 9.5 | 2.3 (27%) | 4 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | 1 | 37 | 8.8 | **4.19** | 10.1 | 1.15 | 1.2 | 9.9 | 2.6 (29%) | 2 |
| 2 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | 2 | 40 | 8.2 | **4.86** | 9.7 | 1.18 | 1.3 | 9.5 | 2.3 (28%) | 2 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-mmid` | 1 | 37 | 8.7 | **4.28** | 10.1 | 1.17 | 1.2 | 9.8 | 2.4 (28%) | 11 |
| 3 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-mmid` | 2 | 40 | 8.1 | **4.94** | 9.7 | 1.20 | 1.3 | 9.5 | 2.1 (26%) | 11 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 1 | 37 | 8.6 | **4.29** | 10.1 | 1.17 | 1.1 | 9.8 | 2.6 (30%) | 0 |
| 4 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50` | 2 | 40 | 8.2 | **4.87** | 9.7 | 1.18 | 1.2 | 9.5 | 2.3 (28%) | 0 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | 1 | 37 | 9.1 | **4.06** | 10.2 | 1.12 | 1.3 | 9.9 | 2.5 (27%) | 2 |
| 5 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4` | 2 | 40 | 8.7 | **4.61** | 9.7 | 1.12 | 1.2 | 9.5 | 2.7 (31%) | 2 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-mmid` | 1 | 37 | 8.7 | **4.25** | 10.1 | 1.16 | 1.2 | 9.8 | 2.3 (27%) | 4 |
| 6 | `hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 4 --ecores-mmid` | 2 | 40 | 8.3 | **4.82** | 9.7 | 1.17 | 1.3 | 9.5 | 2.2 (27%) | 4 |
