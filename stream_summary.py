"""Summary of a bench_stream.sh run: one row per mode. Usage: python3 stream_summary.py results/stream-<date>"""
import glob, json, os, statistics, sys

d = sys.argv[1]
print(f"# {os.path.basename(d)}\n")
print(open(os.path.join(d, "meta.txt")).read().split("top CPU")[0].strip() + "\n")
print("| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | exit |")
print("|---|---|---|---|---|---|---|---|---|---|---|")
for js in sorted(glob.glob(os.path.join(d, "*.json")), key=lambda p: int(os.path.basename(p).split("-")[0])):
    name = os.path.basename(js)[:-5]
    base = js[:-5]
    code = open(base + ".exit").read().strip()
    mode = open(base + ".cmd").read().split("--mode", 1)[1].strip()
    try:
        r = json.loads(open(js).read().strip().splitlines()[-1])
    except (IndexError, ValueError):
        print(f"| {name.split('-')[0]} | {mode} | – | – | – | – | – | – | – | – | {code} |")
        continue
    rows = []
    for line in open(base + ".monitor.tsv").read().splitlines()[1:]:
        try:
            rows.append([float(x) for x in line.split("\t")])
        except ValueError:
            pass
    busy = [x[1] for x in rows if x[1] > 1]
    disk = f"{statistics.median(busy):.0f}" if busy else "–"
    swap = f"{max(x[2] for x in rows):.0f}" if rows else "–"
    print(f"| {name.split('-')[0]} | `{mode}` | **{r['tg_tps']:.2f}** | {r['pp_tps']:.2f} | {r['tg_tokens']} | "
          f"{r.get('majflt_per_tok', 0):.0f} | {r['read_gb']:.1f} | {r['wait_s']:.1f} | {disk} | {swap} | {code} |")
