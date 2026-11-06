# llama-20261106-205538

- date: 2026-11-06 20:55:38 +0500
- llama.cpp: version: 0.9.0 (build 12110, commit cd959bae9)
- power: 'AC Power'
- swap: total = 3072.00M  used = 2457.94M  free = 614.06M  (encrypted)
- memory: System-wide memory free percentage: 71%

| config | test | median t/s | runs | disk MB/s (median busy) | swap MB start→max | swapouts MB | exit |
|---|---|---|---|---|---|---|---|
| cpu-moe | pp512 | 12.52 | 12.33, 12.70 | 430 (154 s) | 2458→2458 | 0 | 0 |
| cpu | pp512 | 9.92 | 9.86, 9.99 | 409 (184 s) | 2458→2458 | 0 | 0 |

## Warnings

- cpu-moe: started with 2458 MB swap in use
- cpu: started with 2458 MB swap in use
