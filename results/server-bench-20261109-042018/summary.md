# results/server-bench-20261109-042018

| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 143 | 29.7 | 4.82 | 144 | 3.841 | 8.11 | 0 | 3.0 | yes | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 49% of a core > 30% (cmux 30, 2.1.319 7, NeptuneOneWallpa 6, VTDecoderXPCServ 4, coreaudiod 3)
