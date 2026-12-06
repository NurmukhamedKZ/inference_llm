| group | nodes/token | ms/token (net) | % of floor 84 | weight MB/token | GB/s |
|---|---|---|---|---|---|
| matmul hc_* (gated residual) | 160 | 39.7 | 47% | 676 | 17 |
| matmul DeltaNet | 90 | 9.8 | 12% | 665 | 68 |
| matmul experts (q4_K) | 100 | 7.1 | 8% | 472 | 67 |
| matmul output (vocab) | 1 | 5.8 | 7% | 417 | 72 |
| DeltaNet ops (+ state copies) | 992 | 2.9 | 3% | 0 | 0 |
| matmul attention | 40 | 2.2 | 3% | 155 | 70 |
| matmul experts (q6_K) | 20 | 2.1 | 3% | 138 | 66 |
| matmul sparse-attn indexer | 20 | 1.8 | 2% | 26 | 15 |
| matmul shared expert | 160 | 1.1 | 1% | 77 | 67 |
| matmul router | 40 | 1.1 | 1% | 84 | 77 |
| other elementwise | 1079 | 0.4 | 0% | 0 | 1 |
| matmul other (output_hc_down.weight) | 1 | 0.3 | 0% | 4 | 14 |
| hc_* ops | 645 | 0.3 | 0% | 0 | 0 |
| attention ops (FA, indexer, rope, KV) | 241 | 0.2 | 0% | 0 | 0 |
| MoE routing/combine ops | 920 | 0.2 | 0% | 0 | 0 |
| matmul n-gram (ple_key/value) | 3 | 0.2 | 0% | 12 | 55 |
| matmul other (output_hc_up.weight) | 1 | 0.2 | 0% | 4 | 22 |
| host: graph reuse + inputs + after the graph | 2 | 0.1 | 0% | 0 | 0 |
| norms | 173 | 0.0 | 0% | 0 | 0 |
| empty ops (views) | 703 | 0.0 | 0% | 0 | 0 |
| **sum of nodes** | 5391 | **75.4** | 90% | 2730 | |
| **rest: barriers/imbalance, thread start/join, callback** | | **8.6** | 10% | | |
