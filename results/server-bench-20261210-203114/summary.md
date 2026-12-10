# results/server-bench-20261210-203114

| # | mode | runs | tg tok/s | pp2048 tok/s | TTFT2048 s | pp8186 tok/s | TTFT8186 s | wired GB | swap Δ MB | swapouts MB | tokens = run 1 | exit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 GGML_BF16_NEON=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 4096` | 3 | 7.86 (6.96-9.11) | 77.2 (68.4-95.8) | 27 (21-30) | 88.5 (85.0-102.2) | 93 (80-96) | 6.9 | -48 (-160-0) | 0 | yes | 0 |
| 2 | `BMOE=research/repos/bigmoeonedge/src/build/bin/bmoe-server --auto --data-dir research/repos/bigmoeonedge` | 3 | 6.26 (6.25-6.45) | 120.6 (92.0-140.8) | 17 (15-23) | 112.6 (111.9-133.2) | 73 (62-74) | 7.0 | 488 (0-543) | 612 (0-636) | NO | 0 |
| 3 | `BMOE=research/repos/bigmoeonedge/src/build/bin/bmoe-server --auto --data-dir research/repos/bigmoeonedge --device-cache-mb 3276` | 3 | 5.93 (5.44-6.58) | 145.8 (111.2-146.2) | 14 (14-19) | 147.9 (125.5-164.2) | 56 (50-66) | 9.5 | 150 (-72-172) | 189 (0-224) | NO | 0 |

**Warning: dirty background** — dirty: before: foreign CPU 128% of a core > 30% (WhatsApp 61, Яндекс М 36, Яндекс М 22, plugin-container 5, 2.1.341 4)
