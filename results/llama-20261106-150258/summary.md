# llama-20261106-150258

- date: 2026-11-06 15:02:58 +0500
- llama.cpp: version: 0.9.0 (build 12110, commit cd959bae9)
- power: 'AC Power'
- swap: total = 3072.00M  used = 1726.88M  free = 1345.12M  (encrypted)
- memory: System-wide memory free percentage: 84%

| config | test | median t/s | runs | disk MB/s (median busy) | swap MB start→max | swapouts MB | exit |
|---|---|---|---|---|---|---|---|
| cpu-moe | pp128 | 4.17 | 3.90, 4.17, 4.30 | 420 (198 s) | 1727→1727 | 0 | 0 |
| cpu-moe | tg32 | 2.08 | 2.08, 2.24, 1.95 | 420 (198 s) | 1727→1727 | 0 | 0 |
| cpu | pp128 | 3.57 | 3.45, 3.57, 3.57 | 462 (219 s) | 1407→1407 | 0 | 0 |
| cpu | tg32 | 2.13 | 2.13, 2.21, 1.98 | 462 (219 s) | 1407→1407 | 0 | 0 |

## Warnings

- cpu-moe: started with 1727 MB swap in use
- cpu: started with 1407 MB swap in use
