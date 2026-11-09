# results/server-bench-20261109-034912

| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 512` | 77 | 79.2 | 0.97 | 64 | 1.388 | 3.23 | 0 | 10.1 | yes | 0 |
| 2 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 77 | 20.3 | 3.80 | 64 | 3.277 | 8.06 | 0 | 3.0 | yes | 0 |
| 3 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 512` | 77 | 19.6 | 3.93 | 64 | 3.241 | 8.13 | 4 | 4.0 | yes | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 247% of a core > 30% (node 143, mds_stores 28, fseventsd 25, launchd 22, mds 19, Finder 9)
