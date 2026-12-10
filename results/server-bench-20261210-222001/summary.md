# results/server-bench-20261210-222001

| # | mode | runs | tg tok/s | pp2048 tok/s | TTFT2048 s | pp8186 tok/s | TTFT8186 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 GGML_BF16_NEON=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 4096` | 2 | 7.31 (6.16-8.46) | 90.6 (82.9-98.3) | 23 (21-25) | 97.8 (96.1-99.5) | 84 (82-85) | 6.5 | -60 (-96--24) | 0 | yes | 0 |
| 2 | `BMOE=research/repos/bigmoeonedge/src/build/bin/bmoe-server --no-auto --data-dir research/repos/bigmoeonedge -t 8 --dense-weights pinned --dense-mapped token_embd.weight;per_layer_token_embd.weight --moe-stream --cache-mb 4400 --prefill-device MTL0 --prefill-best-effort --prefill-slots-on-demand --ubatch 1024` | 2 | 7.58 (7.23-7.93) | 131.5 (131.4-131.5) | 16 (16-16) | 113.0 (109.7-116.3) | 73 (71-75) | 6.6 | 336 (256-417) | 382 (277-487) | NO | 0 |
| 3 | `BMOE=research/repos/bigmoeonedge/src/build/bin/bmoe-server --no-auto --data-dir research/repos/bigmoeonedge -t 8 --dense-weights pinned --dense-mapped token_embd.weight;per_layer_token_embd.weight --moe-stream --cache-mb 4400 --prefill-device MTL0 --prefill-best-effort --prefill-slots-on-demand --ubatch 1024 -ctk f16 -ctv f16` | 2 | 6.47 (6.00-6.95) | 124.7 (121.0-128.4) | 17 (16-17) | 118.9 (114.5-123.4) | 69 (67-72) | 6.5 | -8 | 0 | NO | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 80% of a core > 30% (cmux 39, coreaudiod 14, launchd 10, loginwindow 10, corespeechd 7)
