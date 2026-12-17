#!/usr/bin/env python3
"""Ramp shape: per-chunk intervals bucketed by chunk index (1-5,6-10,11-20,21-40,41-100),
plus the first 15 intervals verbatim, for selected jobs from pulled JSONLs."""
import json, statistics

def buckets(times):
    iv = [b - a for a, b in zip(times, times[1:])]
    out = []
    for lo, hi in [(0, 5), (5, 10), (10, 20), (20, 40), (40, 100)]:
        seg = iv[lo:hi]
        out.append(round(statistics.median(seg) * 1000, 1) if seg else None)
    return out, [round(x * 1000, 1) for x in iv[:15]]

for sess, fn in [("A2", "results-A2.jsonl"), ("D", "results-D.jsonl"), ("A", "results-A.jsonl"), ("H", "results-H.jsonl"), ("I", "results-I.jsonl"), ("K", "results-K.jsonl"), ("L", "results-L.jsonl"), ("M", "results-M.jsonl"), ("N", "results-N.jsonl"), ("O", "results-O.jsonl")]:
    rows = {json.loads(l)["label"]: json.loads(l) for l in open(fn, encoding="utf-8")}
    for label in ("long-1", "long-2", "short-1"):
        r = rows.get(label)
        if not r:
            continue
        times = [c[0] for c in r["chunks"]]
        b, first15 = buckets(times)
        print(f"{sess} {label}: buckets_ms(1-5,6-10,11-20,21-40,41-100)={b}")
        print(f"   first15_intervals_ms={first15}")
