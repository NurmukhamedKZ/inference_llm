"""Summary of one bench_llama.sh run directory, as Markdown.

Usage: python3 bench_summary.py results/llama-<date>
Per config: median t/s of every test with all repetitions, disk MB/s while busy, swap traffic,
exit code, and warnings that make a run "dirty" (swap activity, low free memory, battery, errors).
"""
import glob, json, os, re, statistics, sys

PAGE = 16384  # bytes, Apple Silicon


def vm(path):
    out = {}
    for line in open(path):
        m = re.match(r"(Pageins|Pageouts|Swapins|Swapouts):\s+(\d+)", line)
        if m:
            out[m[1]] = int(m[2])
    return out


def monitor(path):
    rows = []
    for line in open(path).read().splitlines()[1:]:
        try:
            rows.append([float(x) for x in line.split("\t")])
        except ValueError:
            pass  # a sample cut by kill
    return rows


def main(d):
    meta = open(os.path.join(d, "meta.txt")).read()
    print(f"# {os.path.basename(d)}\n")
    for key in ("date", "llama.cpp", "power", "swap", "memory"):
        m = re.search(rf"^{key}: (.*)$", meta, re.M)
        print(f"- {key}: {m[1] if m else '?'}")
    warnings = []
    if "AC Power" not in meta:
        warnings.append("not on AC power")
    warnings += [f"dirty run, {l[7:]}" for l in re.findall(r"^dirty: .*$", meta, re.M)]  # bench_bg.sh
    print("\n| config | test | median t/s | runs | disk MB/s (median busy) | swap MB start→max | swapouts MB | exit |")
    print("|---|---|---|---|---|---|---|---|")
    for jl in sorted(glob.glob(os.path.join(d, "*.jsonl"))):
        name = os.path.basename(jl)[:-6]
        base = os.path.join(d, name)
        code = open(base + ".exit").read().strip()
        rows = monitor(base + ".monitor.tsv")
        busy = [r[1] for r in rows if r[1] > 1]
        disk = f"{statistics.median(busy):.0f} ({len(busy)} s)" if busy else "–"
        swap = f"{rows[0][2]:.0f}→{max(r[2] for r in rows):.0f}" if rows else "–"
        before, after = vm(base + ".vm_before"), vm(base + ".vm_after")
        swapout = (after.get("Swapouts", 0) - before.get("Swapouts", 0)) * PAGE / 2**20
        tests = [json.loads(l) for l in open(jl) if l.strip()]
        if not tests:
            print(f"| {name} | – | – | – | {disk} | {swap} | {swapout:.0f} | {code} |")
        for t in tests:
            kind = f"pp{t['n_prompt']}" if t["n_prompt"] else f"tg{t['n_gen']}"
            ts = t["samples_ts"]
            runs = ", ".join(f"{x:.2f}" for x in ts)
            print(f"| {name} | {kind} | {statistics.median(ts):.2f} | {runs} | {disk} | {swap} | {swapout:.0f} | {code} |")
        if code != "0" or not tests:
            err = [l.strip() for l in open(base + ".stderr") if re.search(r"error|fail|abort", l, re.I)]
            warnings.append(f"{name}: exit {code}, " + ("; ".join(dict.fromkeys(err[-3:])) or "see .stderr"))
        if swapout > 64:
            warnings.append(f"{name}: {swapout:.0f} MB swapped out during the run, numbers are dirty")
        if rows and rows[0][2] > 1024:
            warnings.append(f"{name}: started with {rows[0][2]:.0f} MB swap in use")
        if rows and min(r[3] for r in rows) < 10:
            warnings.append(f"{name}: free memory fell to {min(r[3] for r in rows):.0f}%")
    print("\n## Warnings\n")
    print("\n".join(f"- {w}" for w in warnings) if warnings else "- none: clean run")


if __name__ == "__main__":
    main(sys.argv[1])
