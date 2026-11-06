total samples (4 compute threads) 67511
| vec_dot q8_0 | 22.8% | 34.9 |
| spin: barriers / waiting | 16.8% | 25.7 |
| vec_dot q6_K | 15.6% | 23.9 |
| vec_dot iq2_s | 10.6% | 16.3 |
| vec_dot iq3_xxs | 8.4% | 12.8 |
| vec_dot bf16 | 7.2% | 11.1 |
| vec_dot iq4_nl | 3.7% | 5.6 |
| other ops | 3.1% | 4.7 |
| mul_mat glue + src1 quantize | 2.5% | 3.8 |
| vec_dot f32 | 2.5% | 3.8 |
| memmove / get_rows (state copies) | 2.0% | 3.1 |
| vec_dot q2_0 | 2.0% | 3.1 |
| vec_dot iq2_xxs | 1.9% | 3.0 |
| thread create/join | 0.6% | 0.9 |
| vec_dot q5_0 | 0.1% | 0.2 |
| vec_dot f16 | 0.1% | 0.1 |
