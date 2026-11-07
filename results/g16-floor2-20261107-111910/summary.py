"""G16 floor summary: per variant medians of per-token ms, tokens 1-100 (cold) and 161-300 (steady). Usage: python3 summary.py <dir>"""
import glob, os, statistics as st, sys, collections
d = sys.argv[1]
by = collections.defaultdict(list)
for f in sorted(glob.glob(f"{d}/floor-*.tsv")):
    _, r, v = os.path.basename(f)[:-4].split("-", 2)
    rows = [l.split("\t") for l in open(f).read().splitlines()[1:]]
    ms = [float(x[4]) * 1000 for x in rows if x[1] == "1"]
    by[v].append((int(r), st.median(ms[:100]), st.median(ms[160:]), [st.mean(ms[i:i + 30]) for i in range(0, len(ms), 30)]))
order = ["base", "ec4", "ec4-nommid", "ec6", "ec6-nommid"]
base = {r: (c, s) for r, c, s, _ in by["base"]}
out = ["| вариант | пол 1–100, мс | пол 161–300 (устойчиво), мс | к базе, устойчиво | по кругам (1–100 / 161–300) |", "|---|---|---|---|---|"]
for v in [v for v in order if v in by]:
    rs = sorted(by[v])
    c = st.median(x[1] for x in rs); s = st.median(x[2] for x in rs)
    b = st.median(x[1] for x in by["base"]), st.median(x[2] for x in by["base"])
    out.append(f"| `{v}` | {c:.1f} | {s:.1f} | {s / b[1] - 1:+.1%} | " + "; ".join(f"{x[1]:.1f} / {x[2]:.1f}" for x in rs) + " |")
out.append("\nСредние по 30 токенов (круг 1):\n")
for v in [v for v in order if v in by]:
    out.append(f"- `{v}`: " + " ".join(f"{m:.0f}" for m in sorted(by[v])[0][3]))
open(f"{d}/summary.md", "w").write("\n".join(out) + "\n"); print("\n".join(out))
