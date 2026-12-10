"""B12: shares of prefill time from the "b12:" lines (LLAMA_EXPERT_STATS=1) of a bench_server.sh run. Usage: python3 profile_b12.py <results dir>"""
import glob, re, sys

d = sys.argv[1]
print('| run | ubatch | tokens | wall s | expert upload: CPU copy | + GPU blit | **delivery share** | GPU compute | SSD wait | rest | uploaded GB |')
print('|' + '---|' * 11)
for spec in sorted(glob.glob(f'{d}/*.spec'), key=lambda p: int(p.split('/')[-1].split('.')[0])):
    run = spec.split('/')[-1].split('.')[0]
    ub = re.search(r'-ub (\d+)', open(spec).read()).group(1)
    t = {}
    for line in open(spec[:-4] + 'stderr', errors='replace'):
        if ' b12: ' in line:
            w = line.split(' b12: ')[1].split()
            v = {w[i]: float(w[i + 1]) for i in range(0, len(w), 2)}
            if v['tok'] >= 512:  # the ubatches of the 2k and 8k prompts
                for k, x in v.items():
                    t[k] = t.get(k, 0) + x
    if not t:
        continue
    w = t['wall']
    pc = lambda x: f'{x:.1f} ({100 * x / w:.0f}%)'
    up = t['up_cpu'] + t['up_gpu']
    print(f"| {run} | {ub} | {t['tok']:.0f} | {w:.1f} | {pc(t['up_cpu'])} | {pc(t['up_gpu'])} | **{100 * up / w:.0f}%** | {pc(t['gpu'])} | {pc(t['ssd_wait'])} | {pc(w - up - t['gpu'] - t['ssd_wait'])} | {t['up_gb']:.0f} |")
