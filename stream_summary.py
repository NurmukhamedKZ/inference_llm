"""Summary of a bench_stream.sh run: one row per mode. Usage: python3 stream_summary.py results/stream-<date>"""
import glob, json, os, re, statistics, sys


def vm(path, key):  # a vm_stat counter, None if the file is missing (runs before vm_* were saved)
    try:
        return int(re.search(key + r":\s+(\d+)", open(path).read()).group(1))
    except (OSError, AttributeError):
        return None


d = sys.argv[1]
print(f"# {os.path.basename(d)}\n")
print(open(os.path.join(d, "meta.txt")).read().split("top CPU")[0].strip() + "\n")
print("| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | moe-cache hit % | exit |")
print("|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|")
for js in sorted(glob.glob(os.path.join(d, "*.json")), key=lambda p: int(os.path.basename(p).split("-")[0])):
    name = os.path.basename(js)[:-5]
    base = js[:-5]
    code = open(base + ".exit").read().strip()
    mode = open(base + ".cmd").read().split("--mode", 1)[1].strip()
    try:
        r = json.loads(open(js).read().strip().splitlines()[-1])
    except (IndexError, ValueError):
        print(f"| {name.split('-')[0]} | {mode} | – | – | – | – | – | – | – | – | – | – | – | – | {code} |")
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
    wired = [x[4] for x in rows if len(x) > 4]
    wired = f"{max(wired):.1f}" if wired else "–"
    d = {k: (vm(base + ".vm_after", k), vm(base + ".vm_before", k)) for k in ("Swapouts", "Decompressions")}
    so, dc = (f"{a - b}" if a is not None and b is not None else "–" for a, b in d.values())
    if dc != "–":
        dc = f"{int(dc) / 1e6:.1f}"
    # generation batches (ubatch <= 8): warmup + measured prompts
    hit = re.search(r"ubatch <= 8: .*hit rate = ([\d.]+)%", open(base + ".stderr", errors="replace").read())
    hit = hit.group(1) if hit else "–"
    print(f"| {name.split('-')[0]} | `{mode}` | **{r['tg_tps']:.2f}** | {r['pp_tps']:.2f} | {r['tg_tokens']} | "
          f"{r.get('majflt_per_tok', 0):.0f} | {r['read_gb']:.1f} | {r['wait_s']:.1f} | {disk} | {swap} | {so} | {dc} | {wired} | {hit} | {code} |")
