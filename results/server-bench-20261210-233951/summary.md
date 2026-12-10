# results/server-bench-20261210-233951

| # | mode | runs | tg tok/s | pp2048 tok/s | TTFT2048 s | pp8186 tok/s | TTFT8186 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 GGML_BF16_NEON=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 4096` | 3 | 8.43 (7.43-8.89) | 87.3 (77.3-95.1) | 23 (22-27) | 99.9 (91.5-105.6) | 82 (78-90) | 6.9 | -336 (-1025--8) | 0 (0-11) | yes | 0 |
| 2 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 GGML_BF16_NEON=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_SLOTS=1 -ub 4096` | 3 | 8.29 (8.16-9.40) | 124.0 (109.2-131.2) | 17 (16-19) | 119.2 (111.6-128.8) | 69 (64-73) | 7.9 | -16 (-44-0) | 0 (0-421) | yes | 0 |
| 3 | `BMOE=research/repos/bigmoeonedge/src/build/bin/bmoe-server --no-auto --data-dir research/repos/bigmoeonedge -t 8 --dense-weights pinned --dense-mapped token_embd.weight;per_layer_token_embd.weight --moe-stream --cache-mb 4400 --prefill-device MTL0 --prefill-best-effort --prefill-slots-on-demand --ubatch 1024 -ctk f16 -ctv f16` | 3 | 6.99 (6.05-7.31) | 145.8 (124.9-151.6) | 14 (14-17) | 131.7 (128.7-147.8) | 62 (56-64) | 7.0 | -96 (-104--16) | 0 | NO | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 55% of a core > 30% (coreaudiod 13, plugin-container 13, Firefox GPU Help 12, firefox 8, corespeechd 8)
