#!/usr/bin/env python3
"""llama-server client and summary for bench_server.sh (G18).

run:     wait for /health, warmup with the prompt file's last prompt (16 tokens), then each prompt of --range through
         /completion with stream_bench's chat template, temperature 0, cache_prompt false; one JSON line per prompt
         (the server's `timings`, generated token ids) to stdout.
summary: per mode prefill and generation tok/s (sums over prompts), wired / swap from monitor.tsv, and whether the
         generated tokens equal mode 1's (bit-exact check of a system change).
--selftest: assert checks of the prompt file reader and the summary arithmetic.
"""
import json, os, statistics, sys, time, urllib.request


def read_lines(path):  # as stream_bench: # comments, \n = newline
    out = []
    for line in open(path, encoding='utf-8'):
        line = line.rstrip('\n')
        if line and not line.startswith('#'):
            out.append(line.replace('\\n', '\n'))
    return out


def template(p):
    return '<|im_start|>user\n' + p + '<|im_end|>\n<|im_start|>assistant\n<think>\n\n</think>\n\n'


def post(port, body, timeout=3600):
    req = urllib.request.Request(f'http://127.0.0.1:{port}/completion', json.dumps(body).encode(),
                                 {'Content-Type': 'application/json'})
    with urllib.request.urlopen(req, timeout=timeout) as r:
        return json.load(r)


def wait_health(port, pid, limit=900):
    t0 = time.time()
    while time.time() - t0 < limit:
        if pid:
            try: os.kill(pid, 0)
            except OSError: sys.exit('server exited before /health')
        try:
            with urllib.request.urlopen(f'http://127.0.0.1:{port}/health', timeout=5) as r:
                if r.status == 200: return time.time() - t0
        except Exception:
            pass
        time.sleep(1)
    sys.exit('no /health')


def run(a):
    prompts = read_lines(a.prompts)
    lo, hi = map(int, a.range.split('-'))
    load_s = wait_health(a.port, a.pid)
    print(json.dumps({'load_s': round(load_s, 1)}), flush=True)
    order = [(-1, prompts[-1], 16)] + [(i, prompts[i], a.n) for i in range(lo, min(hi, len(prompts) - 1) + 1)]
    for i, p, n in order:
        r = post(a.port, {'prompt': template(p), 'n_predict': n, 'temperature': 0, 'cache_prompt': False,
                          'return_tokens': True})
        print(json.dumps({'prompt': i, 'measured': i >= 0, 'timings': r['timings'], 'tokens': r.get('tokens', []),
                          'stop_type': r.get('stop_type')}), flush=True)


def totals(rows):
    m = [r for r in rows if r.get('measured')]
    pn = sum(r['timings']['prompt_n'] for r in m); pms = sum(r['timings']['prompt_ms'] for r in m)
    gn = sum(r['timings']['predicted_n'] for r in m); gms = sum(r['timings']['predicted_ms'] for r in m)
    return {'pp_tokens': pn, 'pp_s': pms / 1e3, 'pp_tps': pn / (pms / 1e3) if pms else 0,
            'tg_tokens': gn, 'tg_s': gms / 1e3, 'tg_tps': gn / (gms / 1e3) if gms else 0,
            'tokens': [r['tokens'] for r in m]}


def monitor(path):
    rows = [l.rstrip('\n').split('\t') for l in open(path)][1:]
    num = lambda c: [float(r[c]) for r in rows if len(r) > c and r[c] not in ('', 'nan')]
    swap, wired = num(2), num(4)
    return {'wired_max': max(wired, default=0), 'swap_delta_mb': swap[-1] - swap[0] if swap else 0}


def summary(d):
    modes = sorted({f.split('.')[0] for f in os.listdir(d) if f.endswith('.jsonl')}, key=int)
    print(f'# {d}\n')
    print('| # | mode | pp tok | pp s | pp tok/s | tg tok | tg tok/s | wired max GB | swap Δ MB | load s | tokens = #1 | exit |')
    print('|---|---|---|---|---|---|---|---|---|---|---|---|')
    ref = None
    for m in modes:
        rows = [json.loads(l) for l in open(f'{d}/{m}.jsonl') if l.strip()]
        t = totals(rows)
        mon = monitor(f'{d}/{m}.monitor.tsv')
        load = next((r['load_s'] for r in rows if 'load_s' in r), '')
        if ref is None: ref = t['tokens']
        same = 'yes' if t['tokens'] == ref else 'NO'
        spec = open(f'{d}/{m}.spec').read().strip()
        ex = open(f'{d}/{m}.exit').read().strip() if os.path.exists(f'{d}/{m}.exit') else '?'
        print(f"| {m} | `{spec}` | {t['pp_tokens']} | {t['pp_s']:.1f} | {t['pp_tps']:.2f} | {t['tg_tokens']} | "
              f"{t['tg_tps']:.3f} | {mon['wired_max']:.2f} | {mon['swap_delta_mb']:.0f} | {load} | {same} | {ex} |")
    meta = open(f'{d}/meta.txt').read()
    if 'dirty:' in meta:
        print('\n**Warning: dirty background** — ' + '; '.join(l for l in meta.splitlines() if l.startswith('dirty:')))


def selftest():
    import tempfile
    with tempfile.NamedTemporaryFile('w', suffix='.txt', delete=False) as f:
        f.write('# c\na\\nb\n\nlast\n')
    assert read_lines(f.name) == ['a\nb', 'last']
    tm = lambda pn, pms, gn, gms: {'prompt_n': pn, 'prompt_ms': pms, 'predicted_n': gn, 'predicted_ms': gms}
    rows = [{'load_s': 1}, {'measured': False, 'timings': tm(9, 9, 9, 9), 'tokens': [0]},
            {'measured': True, 'timings': tm(100, 2000, 10, 2000), 'tokens': [1]},
            {'measured': True, 'timings': tm(300, 2000, 30, 8000), 'tokens': [2]}]
    t = totals(rows)
    assert t['pp_tokens'] == 400 and t['pp_tps'] == 100 and t['tg_tps'] == 4 and t['tokens'] == [[1], [2]]
    print('selftest ok')


if __name__ == '__main__':
    import argparse
    if sys.argv[1:] == ['--selftest']: selftest(); sys.exit()
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('--port', type=int, default=8091); r.add_argument('--prompts', required=True)
    r.add_argument('--range', default='1-3'); r.add_argument('-n', type=int, default=48); r.add_argument('--pid', type=int, default=0)
    s = sub.add_parser('summary'); s.add_argument('dir')
    a = ap.parse_args()
    run(a) if a.cmd == 'run' else summary(a.dir)
