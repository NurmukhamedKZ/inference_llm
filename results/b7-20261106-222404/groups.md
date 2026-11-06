| group | nodes/token | ms/token (net) | % of floor 153 | weight MB/token | GB/s |
|---|---|---|---|---|---|
| matmul DeltaNet | 180 | 30.9 | 20% | 2087 | 68 |
| matmul experts (iq2_s) | 52 | 15.1 | 10% | 273 | 18 |
| matmul experts (iq3_xxs) | 34 | 12.3 | 8% | 213 | 17 |
| matmul hc_* (gated residual) | 288 | 11.3 | 7% | 676 | 60 |
| matmul output (vocab) | 3 | 7.5 | 5% | 528 | 70 |
| matmul attention | 48 | 7.3 | 5% | 490 | 67 |
| DeltaNet ops (+ state copies) | 990 | 7.0 | 5% | 118 | 17 |
| matmul n-gram (ple_key/value) | 2 | 5.7 | 4% | 66 | 11 |
| matmul experts (iq4_nl) | 31 | 5.2 | 3% | 286 | 55 |
| matmul shared expert | 192 | 4.3 | 3% | 251 | 58 |
| matmul router | 48 | 3.7 | 2% | 252 | 68 |
| matmul sparse-attn indexer | 24 | 3.5 | 2% | 39 | 11 |
| other elementwise | 1392 | 3.3 | 2% | 1 | 0 |
| matmul experts (q2_0) | 16 | 3.0 | 2% | 74 | 25 |
| matmul experts (iq2_xxs) | 10 | 2.6 | 2% | 42 | 16 |
| MoE routing/combine ops | 1200 | 2.1 | 1% | 0 | 0 |
| hc_* ops | 773 | 1.8 | 1% | 0 | 0 |
| attention ops (FA, indexer, rope, KV) | 289 | 0.6 | 0% | 0 | 0 |
| norms | 207 | 0.5 | 0% | 0 | 0 |
| empty ops (views) | 706 | 0.3 | 0% | 0 | 0 |
| matmul experts (q5_0) | 1 | 0.2 | 0% | 11 | 52 |
| host: graph reuse + inputs + after the graph | 2 | 0.2 | 0% | 0 | 0 |
| **sum of nodes** | 6488 | **128.5** | 84% | 5407 | |
| **rest: barriers/imbalance, thread start/join, callback** | | **24.5** | 16% | | |
