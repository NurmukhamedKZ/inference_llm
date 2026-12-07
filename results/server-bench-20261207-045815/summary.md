# results/server-bench-20261207-045815

| # | mode | runs | tg tok/s | pp2048 tok/s | TTFT2048 s | pp8186 tok/s | TTFT8186 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 2048` | 3 | 7.49 (6.42-7.58) | 90.4 (87.2-90.9) | 23 (23-24) | 83.8 (81.5-84.2) | 98 (97-100) | 5.3 | 0 | 0 | yes | 0 |
| 2 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 2048` | 3 | 7.93 (7.72-7.98) | 96.9 (93.2-97.9) | 21 (21-22) | 90.2 (88.9-90.5) | 91 (90-92) | 5.1 | 0 | 0 | yes | 0 |
| 3 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=2 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 2048` | 3 | 8.05 (7.92-8.12) | 95.1 (94.2-96.1) | 22 (21-22) | 90.6 (90.2-90.8) | 90 (90-91) | 5.0 | 0 | 0 | yes | 0 |
| 4 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 4096` | 3 | 7.68 (7.53-7.71) | 96.0 (95.8-97.9) | 21 (21-21) | 106.7 (104.9-107.1) | 77 (76-78) | 5.7 | 0 | 0 | yes | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 255% of a core > 30% (mediaanalysisd 200, VTDecoderXPCServ 45, aned 3, 2.1.337 3, coreaudiod 2, dataaccessd 2)
