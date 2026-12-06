#!/usr/bin/env python3
"""D8: accept rate and tokens per pass from bench_server.sh jsonl (server `timings`: draft_n, draft_n_accepted).
Usage: python3 d8_accept.py results/server-bench-<date>   (one line per mode)"""
import json, os, sys

def rows(path):
    return [json.loads(l) for l in open(path) if l.strip()]

def main(d):
    for f in sorted(x for x in os.listdir(d) if x.endswith('.jsonl')):
        m = [r for r in rows(f'{d}/{f}') if r.get('measured')]
        if not m: continue
        dn = sum(r['timings'].get('draft_n', 0) for r in m)
        da = sum(r['timings'].get('draft_n_accepted', 0) for r in m)
        gn = sum(r['timings']['predicted_n'] for r in m)
        gms = sum(r['timings']['predicted_ms'] for r in m)
        spec = open(f'{d}/{f[:-6]}.spec').read().strip() if os.path.exists(f'{d}/{f[:-6]}.spec') else ''
        # passes = generated - accepted (each pass emits 1 target token + accepted drafts)
        passes = gn - da
        print(f"{f[:-6]}: tg {gn / (gms / 1e3):.3f} tok/s, drafted {dn}, accepted {da} "
              f"({100 * da / dn:.1f}%)" if dn else f"{f[:-6]}: tg {gn / (gms / 1e3):.3f} tok/s, no drafts",
              f", tokens/pass {gn / passes:.2f}" if dn and passes else '', f" | {spec}")

if __name__ == '__main__':
    main(sys.argv[1])
