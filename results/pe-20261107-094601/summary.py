"""Gate 3 summary: medians per config of pe_bench runs.jsonl -> summary.md. Usage: python3 summary.py <dir>"""
import json, statistics as st, sys, collections
d = sys.argv[1]
runs = [json.loads(l) for l in open(f"{d}/runs.jsonl")]
by = collections.OrderedDict()
for r in runs: by.setdefault(r["cfg"], []).append(r)
base = st.median(r["gbps_steady"] for r in by.get("--p 4", [])) if "--p 4" in by else None
out = ["| вариант | n | ГБ/с первые 5 с | ГБ/с устойчиво (20–60 с) | к 4 P | доля строк E-потоков | E-потоки на E-ядрах | P-потоки на E-ядрах | все замеры устойчиво |",
       "|---|---|---|---|---|---|---|---|---|"]
for c, rs in by.items():
    med = lambda k: st.median(r[k] for r in rs)
    on = lambda sel: st.median(st.mean(t["on_e"] for t in sel(r)) for r in rs)
    steady = med("gbps_steady")
    pe = [t for t in rs[0]["threads"]]
    p = rs[0]["p"]
    eon = f"{on(lambda r: r['threads'][p:]):.0%}" if rs[0]["e"] else "—"
    out.append(f"| `{c}` | {len(rs)} | {med('gbps_5s'):.1f} | {steady:.1f} | {steady / base - 1:+.1%} | {med('e_share'):.1%} | {eon} | "
               f"{on(lambda r: r['threads'][:p]):.0%} | {' / '.join(f'{r['gbps_steady']:.1f}' for r in rs)} |")
out.append("\nПо 5 с (медиана по повторам):\n")
for c, rs in by.items():
    bins = [st.median(b) for b in zip(*(r["bins"] for r in rs))]
    out.append(f"- `{c}`: " + " ".join(f"{b:.0f}" for b in bins))
hashes = {r["out_hash"] for r in runs}
out.append(f"\nout_hash во всех прогонах: {', '.join(hashes)} ({'одинаков' if len(hashes) == 1 else 'РАЗНЫЙ'})")
open(f"{d}/summary.md", "w").write("\n".join(out) + "\n")
print("\n".join(out))
