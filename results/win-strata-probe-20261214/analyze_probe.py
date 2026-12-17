#!/usr/bin/env python3
"""A/B/C probe analysis: per job engine timings + serve-log hit% + chunk-interval
ramp (median interval of chunks 1-20 vs 41-100; chunk ~ token round, spec may
emit 2 tokens/chunk)."""
import json, re, statistics, sys

def hit_lines(path):
    out = []
    for line in open(path, encoding="utf-8", errors="replace"):
        m = re.search(r"done: (\d+) tokens in .*expert cache ([\d.]+)% hit", line)
        if m:
            out.append((int(m.group(1)), float(m.group(2))))
    return out

def med(xs):
    return round(statistics.median(xs), 4) if xs else None

for sess in ("A", "B", "C", "A2", "C2", "D"):
    hits = hit_lines(f"serve-{sess}.out")
    rows = [json.loads(l) for l in open(f"results-{sess}.jsonl", encoding="utf-8")]
    print(f"\n=== Session {sess} (hits={hits}) ===")
    for i, r in enumerate(rows):
        t = r.get("timings") or {}
        chunks = r.get("chunks") or []
        times = [c[0] for c in chunks]
        iv = [round(b - a, 4) for a, b in zip(times, times[1:])]
        early = med(iv[:20]); steady = med(iv[40:100])
        ratio = round(early / steady, 2) if early and steady else None
        u = r.get("usage") or {}
        cached = (u.get("prompt_tokens_details") or {}).get("cached_tokens")
        hit = hits[i][1] if i < len(hits) else None
        print(f"{r['label']:14s} ttft={r['ttft_s']} pred_tok_s={t.get('predicted_per_second')} "
              f"prompt_tok_s={t.get('prompt_per_second')} cached={cached} hit%={hit} "
              f"chunk_iv_early_ms={round(early*1000,1) if early else None} "
              f"steady_ms={round(steady*1000,1) if steady else None} ratio={ratio} err={r['err']}")
