# results/server-bench-20261109-041737

| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 143 | 30.1 | 4.75 | 144 | 4.208 | 8.06 | 0 | 3.0 | yes | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 38% of a core > 30% (cmux 23, NeptuneOneWallpa 6, 2.1.319 4, coreaudiod 3, VTDecoderXPCServ 3)
