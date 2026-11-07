per token over 301 decodes (incl. the prompt): ms per token
| op / mul_mat weight type | calls | busy main | busy workers (mean) | main - workers | wait main | wait workers (mean) |
|---|---|---|---|---|---|---|
| ARGSORT | 48 | 0.80 | 0.00 | +0.80 | 0.00 | 0.80 |
| MUL | 188 | 1.08 | 0.64 | +0.44 | 0.03 | 0.48 |
| UNARY | 402 | 0.42 | 0.12 | +0.30 | 0.06 | 0.35 |
| **all** | | 114.1 | 112.2 | +1.9 | 1.6 | 3.5 |
