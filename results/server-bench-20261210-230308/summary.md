# results/server-bench-20261210-230308

| # | mode | runs | tg tok/s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 GGML_BF16_NEON=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 4096` | 3 | 8.75 (7.92-9.37) | 6.4 | -16 (-16--8) | 0 | yes | 0 |
| 2 | `BMOE=research/repos/bigmoeonedge/src/build/bin/bmoe-server --no-auto --data-dir research/repos/bigmoeonedge -t 8 --dense-weights pinned --dense-mapped token_embd.weight;per_layer_token_embd.weight --ubatch 1024 --moe-stream --cache-mb 4400 -ctk f16 -ctv f16` | 3 | 7.94 (7.85-8.14) | 4.8 | 0 (-8-0) | 0 | NO | 0 |
| 3 | `GGML_BF16_NEON=1 BMOE=research/repos/bigmoeonedge/src/build-g9/bin/bmoe-server --no-auto --data-dir research/repos/bigmoeonedge -t 8 --dense-weights pinned --dense-mapped token_embd.weight;per_layer_token_embd.weight --ubatch 1024 --moe-stream --cache-mb 4400 -ctk f16 -ctv f16` | 3 | 9.28 (7.73-9.36) | 5.2 | 0 | 0 | NO | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 38% of a core > 30% (coreaudiod 11, cmux 8, plugin-container 7, NeptuneOneWallpa 7, Яндекс М 4)
