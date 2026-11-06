# Routing trace `results/trace-20261106-151847`

8 prompts, 342 prompt tokens, 866 generated tokens, 48 MoE layers.

## Router input check

`hc_mixed` records per (token batch, layer): {2: 41952}
- record #0: max relative error vs ffn_moe_logits 1.13e+00
- record #1: max relative error vs ffn_moe_logits 8.55e-07

Router input found.

top-10 of ffn_moe_logits equals ffn_moe_topk for 100.0% of (token, layer) — no selection bias.

## C2. Expert cache (generated tokens; prompt tokens only warm the cache)

Capacity 2900 experts ≈ 5.0 GB (12% of all experts).

| policy | hit rate | MB read per token | tok/s ceiling at 4.5 GB/s |
|---|---|---|---|
| lru | 73.1% | 227 | 20.3 |
| lfu | 45.6% | 459 | 10.0 |
| static | 23.0% | 651 | 7.1 |
| belady | 86.3% | 116 | 39.9 |

Without a cache: 845 MB per token → 5.5 tok/s.

Hit rate vs cache size:

| experts | GB | LRU | LFU | static | Belady |
|---|---|---|---|---|---|
| 1000 | 1.7 | 52.0% | 25.1% | 11.2% | 70.7% |
| 2000 | 3.4 | 66.2% | 37.2% | 17.9% | 81.3% |
| 2900 | 5.0 | 73.1% | 45.6% | 23.0% | 86.3% |
| 4000 | 6.9 | 79.8% | 54.0% | 28.7% | 90.3% |
| 6000 | 10.3 | 87.6% | 66.3% | 38.5% | 93.6% |

Popularity: share of a layer's selections taken by its most used experts (mean over layers):

| top experts per layer | 10 | 30 | 60 | 120 | 256 |
|---|---|---|---|---|---|
| share | 15% | 31% | 46% | 67% | 91% |

## P1 / P2. Next-layer prediction (generated tokens)

| lookahead | guess top-10: correct of 10 | guess top-20: recall of the 10 |
|---|---|---|
| L+1 | 6.57 | 83% |
| L+2 | 5.60 | 74% |
| L+3 | 5.16 | 69% |

## P3. Experts shared with the previous token (same layer, generated tokens)

Mean shared: 4.03 of 10 (random choice would give 0.20).

## D1. Experts needed to verify a draft (union over consecutive generated tokens)

| tokens | union per layer | vs independent |
|---|---|---|
| 2 | 16.0 | 80% of 20 |
| 3 | 21.0 | 70% of 30 |
| 4 | 25.5 | 64% of 40 |

## Q1. Router weight concentration (generated tokens)

| first k experts | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|
| mean weight share | 0.21 | 0.36 | 0.48 | 0.58 | 0.67 | 0.74 | 0.82 | 0.88 | 0.94 | 1.00 |

| rule | experts read per (token, layer) | bytes saved |
|---|---|---|
| drop weight < 0.01 | 10.00 | 0% |
| drop weight < 0.02 | 10.00 | 0% |
| drop weight < 0.03 | 9.97 | 0% |
| drop weight < 0.05 | 9.32 | 7% |
| keep until sum ≥ 0.8 | 7.20 | 28% |
| keep until sum ≥ 0.9 | 8.76 | 12% |
| keep until sum ≥ 0.95 | 9.71 | 3% |

## A5. Prefill: distinct experts per layer

| prompt | tokens | distinct experts per layer (mean) | uniform-choice expectation |
|---|---|---|---|
| 0 | 31 | 94 | 234 |
| 1 | 37 | 116 | 265 |
| 2 | 40 | 111 | 279 |
| 3 | 66 | 138 | 373 |
| 4 | 39 | 123 | 275 |
| 5 | 58 | 159 | 349 |
| 6 | 40 | 104 | 279 |
| 7 | 31 | 109 | 234 |
