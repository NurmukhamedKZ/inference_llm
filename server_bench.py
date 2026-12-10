#!/usr/bin/env python3
"""llama-server client and summary for bench_server.sh (G18, B10).

run:     wait for /health, warmup with the generation file's last prompt (16 tokens), then
           gen: each prompt of --range of --gen through /completion, --n tokens (generation tok/s),
           pp:  each prompt of --pp except its last line (prefill tok/s, time to first token), --pp-n tokens.
         stream_bench's chat template, temperature 0, cache_prompt false, streamed (the client times the first
         token); one JSON line per prompt (the server's `timings`, ttft_s, generated token ids) to stdout.
summary: per mode (same spec = one mode, its runs are rounds): median (min-max) of generation tok/s, prefill tok/s and
         TTFT per long prompt; wired / swap / swapouts; whether the generated text equals the first run's
         (bit-exact check of a system change).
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


def post(port, body, timeout=7200):
    """Streamed /completion: {'ttft_s': client-side time to the first token, 'tokens', 'timings', 'stop_type'}."""
    req = urllib.request.Request(f'http://127.0.0.1:{port}/completion', json.dumps({**body, 'stream': True}).encode(),
                                 {'Content-Type': 'application/json'})
    t0 = time.time(); ttft = None; tokens = []; text = ''; last = {}
    with urllib.request.urlopen(req, timeout=timeout) as r:
        for line in r:
            line = line.decode().strip()
            if not line.startswith('data:'): continue
            d = json.loads(line[5:])
            if (d.get('tokens') or d.get('content')) and ttft is None: ttft = time.time() - t0  # bmoe-server sends no ids (B11)
            tokens += d.get('tokens', [])
            text += d.get('content', '')
            last = d
    return {'ttft_s': round(ttft, 3) if ttft else None, 'tokens': tokens, 'text': text, 'timings': last['timings'],
            'stop_type': last.get('stop_type'), 't0': round(t0, 1), 't1': round(time.time(), 1)}  # unix s: line up with monitor.tsv


def wait_health(port, pid, limit=900):
    t0 = time.time(); no_model = 0
    while time.time() - t0 < limit:
        if pid:
            try: os.kill(pid, 0)
            except OSError: sys.exit('server exited before /health')
        try:
            with urllib.request.urlopen(f'http://127.0.0.1:{port}/health', timeout=5) as r:
                if r.status == 200: return time.time() - t0
        except urllib.error.HTTPError as e:  # bmoe-server stays up after a failed load and says no_model (B11)
            no_model = no_model + 1 if b'no_model' in e.read() else 0
            if no_model >= 10: sys.exit('server has no model: the load failed (see stderr)')
        except Exception:
            pass
        time.sleep(1)
    sys.exit('no /health')


def run(a):
    gen = read_lines(a.gen)
    lo, hi = map(int, a.range.split('-'))
    load_s = wait_health(a.port, a.pid)
    print(json.dumps({'load_s': round(load_s, 1)}), flush=True)
    pp = read_lines(a.pp)[:-1] if a.pp else []
    plo, phi = map(int, a.pp_range.split('-')) if a.pp_range else (0, len(pp) - 1)
    order = [('warmup', -1, gen[-1], 16)] + [('gen', i, gen[i], a.n) for i in range(lo, min(hi, len(gen) - 1) + 1)] \
            + [('pp', i, p, a.pp_n) for i, p in enumerate(pp) if plo <= i <= phi]
    for job, i, p, n in order:
        r = post(a.port, {'prompt': template(p), 'n_predict': n, 'temperature': 0, 'cache_prompt': False,
                          'return_tokens': True})
        print(json.dumps({'job': job, 'prompt': i, 'measured': job != 'warmup', **r}), flush=True)


def metrics(rows):
    """One run: generation tok/s over the gen rows, {pp prompt index: (prompt_n, tok/s, ttft_s)}, gen tokens."""
    m = [r for r in rows if r.get('measured')]
    g = [r['timings'] for r in m if r['job'] == 'gen']
    gn = sum(t['predicted_n'] for t in g); gms = sum(t['predicted_ms'] for t in g)
    pp = {r['prompt']: (r['timings']['prompt_n'], r['timings']['prompt_n'] / r['timings']['prompt_ms'] * 1e3, r['ttft_s'])
          for r in m if r['job'] == 'pp'}
    return {'tg_n': gn, 'tg_tps': gn / (gms / 1e3) if gms else 0, 'pp': pp,
            'tokens': [r['tokens'] for r in m if r['job'] == 'gen'], 'text': [r.get('text') for r in m if r['job'] == 'gen']}


def same_output(a, b):
    """Token ids when both runs have them (the strict check), else the text: bmoe-server sends no ids (B11)."""
    key = 'tokens' if all(a['tokens']) and all(b['tokens']) else 'text'
    return a[key] == b[key]


def monitor(path):
    rows = [l.rstrip('\n').split('\t') for l in open(path)][1:]
    num = lambda c: [float(r[c]) for r in rows if len(r) > c and r[c] not in ('', 'nan')]
    swap, wired = num(2), num(4)
    return {'wired_max': max(wired, default=0), 'swap_delta_mb': swap[-1] - swap[0] if swap else 0}


def swapouts(d, i):  # pages swapped out between vm_before and vm_after, None if a file is missing
    def pages(f):
        try:
            return next(int(l.split(':')[1].strip(' .\n')) for l in open(f) if l.startswith('Swapouts'))
        except (OSError, StopIteration):
            return None
    a, b = pages(f'{d}/{i}.vm_before'), pages(f'{d}/{i}.vm_after')
    return None if a is None or b is None else (b - a) * 16384 / 1e6  # MB


def med(xs, fmt):
    xs = [x for x in xs if x is not None]
    if not xs: return '-'
    s = fmt.format(statistics.median(xs))
    return s if min(xs) == max(xs) else f'{s} ({fmt.format(min(xs))}-{fmt.format(max(xs))})'


def summary(d):
    runs = sorted({f.split('.')[0] for f in os.listdir(d) if f.endswith('.jsonl')}, key=int)
    groups = {}  # spec -> run ids, in order of first appearance
    for r in runs: groups.setdefault(open(f'{d}/{r}.spec').read().strip(), []).append(r)
    data = {}
    for r in runs:
        rows = [json.loads(l) for l in open(f'{d}/{r}.jsonl') if l.strip()]
        data[r] = (metrics(rows), monitor(f'{d}/{r}.monitor.tsv'), next((x['load_s'] for x in rows if 'load_s' in x), None))
    lens = sorted({i: v[0] for m, _, _ in data.values() for i, v in m['pp'].items()}.items())
    print(f'# {d}\n')
    cols = ['#', 'mode', 'runs', 'tg tok/s'] + [c for _, n in lens for c in (f'pp{n} tok/s', f'TTFT{n} s')] \
           + ['wired GB', 'swap Δ MB', 'swapouts MB', 'tokens = run 1', 'exit']
    print('| ' + ' | '.join(cols) + ' |\n|' + '---|' * len(cols))
    ref = next((data[r][0] for r in runs if data[r][0]['tokens']), None)  # the first run that generated
    for gi, (spec, ids) in enumerate(groups.items(), 1):
        ms = [data[r][0] for r in ids]
        row = [str(gi), f'`{spec}`', str(len(ids)), med([m['tg_tps'] for m in ms if m['tg_n']], '{:.2f}')]
        for i, _ in lens:
            row += [med([m['pp'][i][1] for m in ms if i in m['pp']], '{:.1f}'), med([m['pp'][i][2] for m in ms if i in m['pp']], '{:.0f}')]
        so = [swapouts(d, r) for r in ids]
        ex = [open(f'{d}/{r}.exit').read().strip() if os.path.exists(f'{d}/{r}.exit') else '?' for r in ids]
        row += [f"{max(data[r][1]['wired_max'] for r in ids):.1f}", med([data[r][1]['swap_delta_mb'] for r in ids], '{:.0f}'),
                med(so, '{:.0f}'), 'yes' if ref and all(same_output(data[r][0], ref) for r in ids) else 'NO',
                ','.join(sorted(set(ex)))]
        print('| ' + ' | '.join(row) + ' |')
    meta = open(f'{d}/meta.txt').read()
    if 'dirty:' in meta:
        print('\n**Warning: dirty background** — ' + '; '.join(l for l in meta.splitlines() if l.startswith('dirty:')))


def selftest():
    import tempfile
    with tempfile.NamedTemporaryFile('w', suffix='.txt', delete=False) as f:
        f.write('# c\na\\nb\n\nlast\n')
    assert read_lines(f.name) == ['a\nb', 'last']
    tm = lambda pn, pms, gn, gms: {'prompt_n': pn, 'prompt_ms': pms, 'predicted_n': gn, 'predicted_ms': gms}
    row = lambda job, i, t, tok, ttft=1.5: {'job': job, 'prompt': i, 'measured': job != 'warmup', 'timings': t, 'tokens': tok, 'ttft_s': ttft}
    rows = [{'load_s': 1}, row('warmup', -1, tm(9, 9, 9, 9), [0]),
            row('gen', 1, tm(5, 50, 10, 2000), [1]), row('gen', 2, tm(5, 50, 30, 8000), [2]),
            row('pp', 0, tm(2000, 40000, 8, 900), [3], 41.0), row('pp', 1, tm(8000, 100000, 8, 900), [4], 101.0)]
    m = metrics(rows)
    assert m['tg_n'] == 40 and m['tg_tps'] == 4 and m['tokens'] == [[1], [2]]  # warmup, prefill rows not in tg
    assert m['pp'] == {0: (2000, 50.0, 41.0), 1: (8000, 80.0, 101.0)}
    ids_run = metrics([{**rows[2], 'text': 'hi'}])
    assert same_output(ids_run, metrics([{**rows[2], 'text': 'other'}]))  # both have ids: ids decide
    assert same_output(ids_run, metrics([{**rows[2], 'text': 'hi', 'tokens': []}]))  # no ids: the text decides
    assert not same_output(ids_run, metrics([{**rows[2], 'text': 'other', 'tokens': []}]))
    assert med([4, 5, 6], '{:.1f}') == '5.0 (4.0-6.0)' and med([7], '{:.0f}') == '7' and med([None], '{}') == '-'
    # summary end to end on a fake directory: two rounds of one mode
    with tempfile.TemporaryDirectory() as d:
        open(f'{d}/meta.txt', 'w').write('x')
        for r in ('1', '2'):
            open(f'{d}/{r}.spec', 'w').write('A=1 -ub 512')
            open(f'{d}/{r}.exit', 'w').write('0')
            open(f'{d}/{r}.monitor.tsv', 'w').write('unix\td\tswap\tf\twired\tg\trss\n1\t0\t100\t50\t7.5\t0\t1\n2\t0\t100\t50\t7.9\t0\t1\n')
            open(f'{d}/{r}.vm_before', 'w').write('Swapouts:   100.\n'); open(f'{d}/{r}.vm_after', 'w').write('Swapouts:   100.\n')
            open(f'{d}/{r}.jsonl', 'w').write('\n'.join(json.dumps(x) for x in rows) + '\n')
        import contextlib, io
        out = io.StringIO()
        with contextlib.redirect_stdout(out): summary(d)
        assert '| 1 | `A=1 -ub 512` | 2 | 4.00 | 50.0 | 41 | 80.0 | 101 | 7.9 | 0 | 0 | yes | 0 |' in out.getvalue(), out.getvalue()
    print('selftest ok')


if __name__ == '__main__':
    import argparse
    if sys.argv[1:] == ['--selftest']: selftest(); sys.exit()
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('--port', type=int, default=8091); r.add_argument('--gen', required=True)
    r.add_argument('--range', default='1-3'); r.add_argument('-n', type=int, default=256); r.add_argument('--pid', type=int, default=0)
    r.add_argument('--pp', default=''); r.add_argument('--pp-n', type=int, default=8); r.add_argument('--pp-range', default='')
    s = sub.add_parser('summary'); s.add_argument('dir')
    a = ap.parse_args()
    run(a) if a.cmd == 'run' else summary(a.dir)
