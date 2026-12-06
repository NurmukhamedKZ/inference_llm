## run 1: PREFETCH=1 GGML_SCHED_OFFLOAD_ACCEL=1 GGML_ECORES=4 -ub 2048
gen 1 tokens   216    33.0 s  disk    459 MB/s =   15.2 GB (     70 MB/token)  GPU   8%  wired 5.2 GB
gen 2 tokens   256    39.3 s  disk    558 MB/s =   21.9 GB (     86 MB/token)  GPU   8%  wired 5.1 GB
gen 3 tokens   227    36.8 s  disk    629 MB/s =   23.1 GB (    102 MB/token)  GPU   9%  wired 5.1 GB
pp  0 tokens  2048    24.7 s  disk    634 MB/s =   15.7 GB (      8 MB/token)  GPU  73%  wired 5.2 GB
pp  1 tokens  8186   102.0 s  disk    656 MB/s =   66.9 GB (      8 MB/token)  GPU  80%  wired 5.3 GB
## run 2: _PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 512
gen 1 tokens   216    46.3 s  disk    253 MB/s =   11.7 GB (     54 MB/token)  GPU   7%  wired 2.7 GB
gen 2 tokens   256    68.3 s  disk    310 MB/s =   21.1 GB (     83 MB/token)  GPU   5%  wired 2.7 GB
gen 3 tokens   227    66.3 s  disk    329 MB/s =   21.8 GB (     96 MB/token)  GPU   6%  wired 2.8 GB
pp  0 tokens  2048   152.3 s  disk    408 MB/s =   62.1 GB (     30 MB/token)  GPU  55%  wired 2.9 GB
pp  1 tokens  8186   626.6 s  disk    412 MB/s =  258.3 GB (     32 MB/token)  GPU  57%  wired 3.1 GB
