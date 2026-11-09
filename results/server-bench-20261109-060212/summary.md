# results/server-bench-20261109-060212

| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048` | 2687 | 73.5 | 36.57 | 24 | 4.448 | 7.98 | -8 | 5.1 | yes | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 30% of a core > 30% (cmux 16, Finder 5, 2.1.319 3, 2.1.319 2, coreaudiod 2, mDNSResponder 1)
