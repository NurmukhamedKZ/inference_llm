# llama-20261207-000147

- date: 2026-12-07 00:01:47 +0500
- llama.cpp: version: 1.1.1-dev (build 13026, commit 917435371)
- power: 'AC Power'
- swap: total = 5120.00M  used = 3904.25M  free = 1215.75M  (encrypted)
- memory: System-wide memory free percentage: 35%

| config | test | median t/s | runs | disk MB/s (median busy) | swap MB start→max | swapouts MB | exit |
|---|---|---|---|---|---|---|---|
| cpu-moe | pp128 | 5.78 | 5.78, 5.33, 6.05 | 388 (159 s) | 3904→6051 | 2307 | 0 |
| cpu-moe | tg32 | 1.84 | 1.84, 1.92, 1.45 | 388 (159 s) | 3904→6051 | 2307 | 0 |
| cpu | pp128 | 5.18 | 5.24, 4.64, 5.18 | 402 (168 s) | 6035→6035 | 0 | 0 |
| cpu | tg32 | 1.83 | 1.95, 1.83, 1.68 | 402 (168 s) | 6035→6035 | 0 | 0 |

## Warnings

- dirty run, before: foreign CPU 112% of a core > 30% (WhatsApp 55, cameracaptured 21, Dictator 15, localspeechrecog 11, talagentd 10)
- cpu-moe: 2307 MB swapped out during the run, numbers are dirty
- cpu-moe: started with 3904 MB swap in use
- cpu: started with 6035 MB swap in use
