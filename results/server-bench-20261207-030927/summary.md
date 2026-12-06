# results/server-bench-20261207-030927

| # | mode | runs | tg tok/s | pp2048 tok/s | TTFT2048 s | pp8186 tok/s | TTFT8186 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 1 | 6.74 | 87.5 | 23 | 81.1 | 101 | 5.7 | 0 | 0 | yes | 0 |
| 2 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_SCHED_OFFLOAD_ACCEL=1 GGML_ECORES=6 GGML_ECORES_MMID=1 -ub 2048` | 1 | 6.50 | 86.8 | 24 | 79.4 | 103 | 5.6 | 0 | 0 | yes | 0 |
| 3 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_SCHED_OFFLOAD_ACCEL=1 GGML_ECORES=4 -ub 512` | 1 | 7.80 | 39.7 | 52 | 37.5 | 218 | 5.3 | 0 | 0 | yes | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 40% of a core > 30% (launchd 22, NeptuneOneWallpa 6, 2.1.337 6, VTDecoderXPCServ 4, coreaudiod 2)
