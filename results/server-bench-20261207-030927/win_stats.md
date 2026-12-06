## run 1: AMA_NO_EXPERT_PREFETCH=1 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048
gen 1 tokens   216    36.1 s  disk    438 MB/s =   15.8 GB (     73 MB/token)  GPU  19%  wired 5.4 GB
gen 2 tokens   256    43.5 s  disk    579 MB/s =   25.2 GB (     98 MB/token)  GPU  19%  wired 5.5 GB
gen 3 tokens   227    40.8 s  disk    658 MB/s =   26.8 GB (    118 MB/token)  GPU  20%  wired 5.5 GB
pp  0 tokens  2048    24.9 s  disk    645 MB/s =   16.0 GB (      8 MB/token)  GPU  68%  wired 5.5 GB
pp  1 tokens  8186   102.6 s  disk    655 MB/s =   67.2 GB (      8 MB/token)  GPU  76%  wired 5.7 GB
## run 2: ED_OFFLOAD_ACCEL=1 GGML_ECORES=6 GGML_ECORES_MMID=1 -ub 2048
gen 1 tokens   216    34.6 s  disk    413 MB/s =   14.3 GB (     66 MB/token)  GPU  20%  wired 5.4 GB
gen 2 tokens   256    45.8 s  disk    543 MB/s =   24.8 GB (     97 MB/token)  GPU  19%  wired 5.4 GB
gen 3 tokens   227    43.8 s  disk    603 MB/s =   26.4 GB (    116 MB/token)  GPU  20%  wired 5.5 GB
pp  0 tokens  2048    25.2 s  disk    617 MB/s =   15.5 GB (      8 MB/token)  GPU  66%  wired 5.5 GB
pp  1 tokens  8186   105.1 s  disk    638 MB/s =   67.1 GB (      8 MB/token)  GPU  75%  wired 5.6 GB
## run 3: _PREFETCH=1 GGML_SCHED_OFFLOAD_ACCEL=1 GGML_ECORES=4 -ub 512
gen 1 tokens   216    30.7 s  disk    432 MB/s =   13.3 GB (     61 MB/token)  GPU  21%  wired 5.1 GB
gen 2 tokens   256    38.8 s  disk    583 MB/s =   22.6 GB (     88 MB/token)  GPU  20%  wired 5.1 GB
gen 3 tokens   227    36.7 s  disk    658 MB/s =   24.2 GB (    106 MB/token)  GPU  21%  wired 5.1 GB
pp  0 tokens  2048    52.6 s  disk    967 MB/s =   50.9 GB (     25 MB/token)  GPU  70%  wired 5.2 GB
pp  1 tokens  8186   219.1 s  disk   1045 MB/s =  229.1 GB (     28 MB/token)  GPU  70%  wired 5.3 GB
