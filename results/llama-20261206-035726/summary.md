# llama-20261206-035726

- date: 2026-12-06 03:57:26 +0500
- llama.cpp: version: 1.1.1-dev (build 13026, commit 917435371)
- power: 'AC Power'
- swap: total = 8192.00M  used = 6918.94M  free = 1273.06M  (encrypted)
- memory: System-wide memory free percentage: 61%

| config | test | median t/s | runs | disk MB/s (median busy) | swap MB start→max | swapouts MB | exit |
|---|---|---|---|---|---|---|---|
| cpu-moe | pp128 | 5.84 | 5.84, 5.37, 6.01 | 380 (140 s) | 6919→6919 | 0 | 0 |
| cpu-moe | tg32 | 2.46 | 2.46, 2.96, 2.14 | 380 (140 s) | 6919→6919 | 0 | 0 |
| cpu | pp128 | 4.96 | 4.96, 4.62, 5.22 | 397 (154 s) | 6847→6847 | 0 | 0 |
| cpu | tg32 | 2.33 | 2.33, 2.83, 2.20 | 397 (154 s) | 6847→6847 | 0 | 0 |

## Warnings

- dirty run, before: foreign CPU 98% of a core > 30% (spotlightknowled 83, NeptuneOneWallpa 7, CategoriesServic 5, 2.1.337 4)
- cpu-moe: started with 6919 MB swap in use
- cpu: started with 6847 MB swap in use
