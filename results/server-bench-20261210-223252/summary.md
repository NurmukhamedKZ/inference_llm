# results/server-bench-20261210-223252

| # | mode | runs | tg tok/s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_NO_EXPERT_PREFETCH=1 --no-op-offload -ub 512` | 1 | 4.14 | 2.7 | -8 | 0 | yes | 0 |
| 2 | `BMOE=research/repos/bigmoeonedge/src/build/bin/bmoe-server --no-auto --data-dir research/repos/bigmoeonedge -t 8 --dense-weights pinned --dense-mapped token_embd.weight;per_layer_token_embd.weight --ubatch 512 --moe-stream --cache-mb 4400 -ctk f16 -ctv f16` | 1 | 7.42 | 4.8 | 0 | 0 | NO | 0 |
| 3 | `BMOE=research/repos/bigmoeonedge/src/build/bin/bmoe-server --no-auto --data-dir research/repos/bigmoeonedge -t 8 --dense-weights pinned --dense-mapped token_embd.weight;per_layer_token_embd.weight --ubatch 512 -ctk f16 -ctv f16` | 1 | 6.22 | 5.2 | 0 | 0 | NO | 0 |
| 4 | `BMOE=research/repos/bigmoeonedge/src/build/bin/bmoe-server --no-auto --data-dir research/repos/bigmoeonedge -t 8 --dense-weights pinned --dense-mapped token_embd.weight;per_layer_token_embd.weight --ubatch 512 --moe-stream --cache-mb 4400` | 1 | 5.80 | 5.2 | -16 | 0 | NO | 0 |
| 5 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 4096` | 1 | 5.31 | 6.4 | -48 | 0 | NO | 0 |
| 6 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 GGML_BF16_NEON=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 4096` | 1 | 8.10 | 6.3 | 0 | 0 | NO | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 200% of a core > 30% (mediaanalysisd 177, coreaudiod 8, Яндекс М 6, NeptuneOneWallpa 5, VTDecoderXPCServ 3)
