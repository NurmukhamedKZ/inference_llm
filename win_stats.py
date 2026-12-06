#!/usr/bin/env python3
"""B10: per request window of a bench_server.sh run: mean disk MB/s, GB read, GPU util %, wired GB, from <i>.monitor.tsv
and the t0/t1 of <i>.jsonl rows. Usage: python3 win_stats.py results/server-bench-<date> [run ids...]"""
import json, sys
d = sys.argv[1]
for i in sys.argv[2:] or sorted({f.split('.')[0] for f in __import__('os').listdir(d) if f.endswith('.jsonl')}, key=int):
    mon = [l.rstrip('\n').split('\t') for l in open(f'{d}/{i}.monitor.tsv')][1:]
    mon = [(int(r[0]), *(float(x) if x not in ('', 'nan') else 0.0 for x in r[1:])) for r in mon if len(r) > 6]
    print(f'## run {i}: {open(f"{d}/{i}.spec").read().strip()[-60:]}')
    for l in open(f'{d}/{i}.jsonl'):
        r = json.loads(l)
        if 'timings' not in r or r['job'] == 'warmup': continue
        w = [m for m in mon if r['t0'] - 1 <= m[0] <= r['t1']]
        if not w: continue
        n = len(w); t = r['timings']
        disk = sum(m[1] for m in w) / n
        toks = t['predicted_n'] if r['job'] == 'gen' else t['prompt_n']
        print(f"{r['job']:3} {r['prompt']} tokens {toks:5} {r['t1'] - r['t0']:7.1f} s  disk {disk:6.0f} MB/s = {disk * (r['t1'] - r['t0']) / 1e3:6.1f} GB"
              f" ({disk * (r['t1'] - r['t0']) / 1e3 / max(toks, 1) * 1e3:7.0f} MB/token)  GPU {sum(m[5] for m in w) / n:3.0f}%  wired {max(m[4] for m in w):.1f} GB")
