"""Parse macOS sample(1) call graph: per thread kind, self samples by function, inclusive by function.
usage: sampletree.py file.sample [inclusive-regex...]"""
import re, sys, collections
lines = open(sys.argv[1], errors="replace").read().split("Call graph:")[1].split("Total number in stack")[0].splitlines()
pat = re.compile(r"^(\s*[+!:| ]*)(\d+)\s+(.*)$")
threads = []  # (name, [(depth, count, func)])
for ln in lines:
    m = pat.match(ln)
    if not m: continue
    depth, cnt, rest = len(m[1]), int(m[2]), m[3]
    if rest.startswith("Thread_"):
        threads.append([rest, []]); continue
    func = re.sub(r"\s+\(in .*$", "", rest).strip()
    func = re.sub(r"\s+\+ \d.*$", "", func)
    threads[-1][1].append((depth, cnt, func))
def kind(t):
    fs = [f for _, _, f in t[1][:8]]
    if "main-thread" in t[0]: return "main"
    if any("ggml_graph_compute_secondary_thread" in f for f in fs): return "ggml-worker"
    return "other"
selfc = collections.defaultdict(collections.Counter); incl = collections.defaultdict(collections.Counter); tot = collections.Counter(); nthr = collections.Counter()
for t in threads:
    k = kind(t); nthr[k] += 1
    nodes = t[1]
    for i, (d, c, f) in enumerate(nodes):
        ch = 0; j = i + 1
        while j < len(nodes) and nodes[j][0] > d:
            if all(nodes[x][0] > d for x in range(i+1, j+1)) and (j == i+1 or True):
                pass
            j += 1
        # children = immediate deeper level entries within subtree
        sub = nodes[i+1:j]
        if sub:
            cd = min(x[0] for x in sub)
            ch = sum(x[1] for x in sub if x[0] == cd)
        selfc[k][f] += c - ch
        if d == min(x[0] for x in nodes): tot[k] += c
    # inclusive: count each func once per stack path -> approximate by top-most occurrences
    stack = []
    for d, c, f in nodes:
        while stack and stack[-1][0] >= d: stack.pop()
        if f not in [s[1] for s in stack]: incl[k][f] += c
        stack.append((d, f))
for k in selfc:
    print(f"== {k}: {nthr[k]} threads, {tot[k]} samples")
    for f, c in selfc[k].most_common(25): print(f"  self {c:7d} {100*c/max(tot[k],1):5.1f}%  {f[:110]}")
    for rx in sys.argv[2:]:
        for f, c in incl[k].most_common():
            if re.search(rx, f): print(f"  incl {c:7d} {100*c/max(tot[k],1):5.1f}%  {f[:110]}")
