# results/server-bench-20261207-070421

| # | mode | runs | tg tok/s | pp2048 tok/s | TTFT2048 s | pp8186 tok/s | TTFT8186 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 2048` | 3 | 8.00 (7.75-8.53) | 94.5 (91.5-95.2) | 22 (22-22) | 86.3 (81.6-86.4) | 95 (95-100) | 5.5 | 0 (-16-0) | 0 | yes | 0 |
| 2 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 2048` | 3 | 8.11 (7.20-8.35) | 98.6 (98.2-100.6) | 21 (20-21) | 92.0 (91.9-93.3) | 89 (88-89) | 5.3 | 0 (-8-0) | 0 | yes | 0 |
| 3 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -ub 4096` | 3 | 7.79 (7.77-8.10) | 99.6 (98.0-100.4) | 21 (20-21) | 109.3 (108.2-109.6) | 75 (75-76) | 5.7 | 0 (-8-0) | 0 | yes | 0 |
| 4 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 -b 8192 -ub 8192` | 3 | 7.25 (7.23-7.36) | 97.6 (96.8-99.0) | 21 (21-21) | 117.7 (117.1-119.6) | 70 (68-70) | 6.9 | 78 (0-260) | 95 (0-330) | yes | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 51% of a core > 30% (cmux 20, 2.1.337 9, analyticsd 8, Finder 7, dasd 4, coreaudiod 2)
