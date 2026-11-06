"""Summary of a bench_stream.sh run: one row per mode. Usage: python3 stream_summary.py results/stream-<date>"""
import glob, json, os, re, statistics, sys


def vm(path, key):  # a vm_stat counter, None if the file is missing (runs before vm_* were saved)
    try:
        return int(re.search(key + r":\s+(\d+)", open(path).read()).group(1))
    except (OSError, AttributeError):
        return None


def monitor(base):  # rows of <mode>.monitor.tsv as {column: float}; columns by header (layouts changed)
    lines = open(base + ".monitor.tsv").read().splitlines()
    head, rows = lines[0].split("\t"), []
    for line in lines[1:]:
        try:
            rows.append({k: float(x) for k, x in zip(head, line.split("\t")) if x != "nan"})
        except ValueError:
            pass
    return rows


def col_max(rows, k, fmt=".1f"):
    v = [r[k] for r in rows if k in r]
    return f"{max(v):{fmt}}" if v else "–"


d = sys.argv[1]
print(f"# {os.path.basename(d)}\n")
meta = open(os.path.join(d, "meta.txt")).read()
print(re.split(r"^(?:top CPU|background )", meta, maxsplit=1, flags=re.M)[0].strip() + "\n")
for line in re.findall(r"^dirty: .*$", meta, re.M):  # bench_bg.sh: foreign CPU load above the threshold
    print(f"**Warning, dirty run** — {line[7:]}\n")
print("| # | mode | gen tok/s | prefill tok/s | gen tokens | hard faults/token | read GB | wait s | disk MB/s (median busy) | swap MB max | swapouts | decompr. M | wired GB max | RSS GB max | moe-cache hit % | exit |")
print("|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|")
for js in sorted(glob.glob(os.path.join(d, "*.json")), key=lambda p: int(os.path.basename(p).split("-")[0])):
    name = os.path.basename(js)[:-5]
    base = js[:-5]
    code = open(base + ".exit").read().strip()
    mode = open(base + ".cmd").read().split("--mode", 1)[1].strip()
    try:
        r = json.loads(open(js).read().strip().splitlines()[-1])
    except (IndexError, ValueError):
        print(f"| {name.split('-')[0]} | {mode} | – | – | – | – | – | – | – | – | – | – | – | – | – | {code} |")
        continue
    rows = monitor(base)
    busy = [x["disk_MBps"] for x in rows if x.get("disk_MBps", 0) > 1]
    disk = f"{statistics.median(busy):.0f}" if busy else "–"
    swap, wired, rss = col_max(rows, "swap_used_MB", ".0f"), col_max(rows, "wired_GB"), col_max(rows, "rss_GB")
    vmd = {k: (vm(base + ".vm_after", k), vm(base + ".vm_before", k)) for k in ("Swapouts", "Decompressions")}
    so, dc = (f"{a - b}" if a is not None and b is not None else "–" for a, b in vmd.values())
    if dc != "–":
        dc = f"{int(dc) / 1e6:.1f}"
    # generation batches (ubatch <= 8): warmup + measured prompts
    hit = re.search(r"ubatch <= 8: .*hit rate = ([\d.]+)%", open(base + ".stderr", errors="replace").read())
    hit = hit.group(1) if hit else "–"
    print(f"| {name.split('-')[0]} | `{mode}` | **{r['tg_tps']:.2f}** | {r['pp_tps']:.2f} | {r['tg_tokens']} | "
          f"{r.get('majflt_per_tok', 0):.0f} | {r['read_gb']:.1f} | {r['wait_s']:.1f} | {disk} | {swap} | {so} | {dc} | {wired} | {rss} | {hit} | {code} |")

# prefill per prompt (time to first token = the prompt's llama_decode), from the .tsv; old .tsv
# files without the profile columns are skipped
print("\n| # | mode | prompt | tokens | prefill s | prefill tok/s | disk GB | disk GB/s | CPU cores | pool GB | wait s (share) | GPU % (median, run) |")
print("|---|---|---|---|---|---|---|---|---|---|---|---|")
for js in sorted(glob.glob(os.path.join(d, "*.json")), key=lambda p: int(os.path.basename(p).split("-")[0])):
    base = js[:-5]
    cmd = open(base + ".cmd").read().split()
    mode = " ".join(cmd).split("--mode", 1)[1].strip()
    lo, hi = map(int, cmd[cmd.index("--prompts") + 1].split("-"))
    try:
        lines = open(base + ".tsv").read().splitlines()
    except OSError:
        continue
    head = lines[0].split("\t")
    if "disk_gb" not in head:
        continue
    gpu = [x["gpu_util_pct"] for x in monitor(base) if "gpu_util_pct" in x]
    g = f"{statistics.median(gpu):.0f}" if gpu else "–"
    for line in lines[1:]:
        r = dict(zip(head, line.split("\t")))
        if r["phase"] != "0" or not lo <= int(r["prompt"]) <= hi:
            continue  # generation steps, warmup prompt
        n, s, disk, cpu, pool, wait = (float(r[k]) for k in ("tokens", "seconds", "disk_gb", "cpu_s", "pool_gb", "wait_s"))
        print(f"| {os.path.basename(base).split('-')[0]} | `{mode}` | {r['prompt']} | {n:.0f} | {s:.1f} | **{n / s:.2f}** | {disk:.1f} | "
              f"{disk / s:.2f} | {cpu / s:.1f} | {pool:.1f} | {wait:.1f} ({wait / s:.0%}) | {g} |")
