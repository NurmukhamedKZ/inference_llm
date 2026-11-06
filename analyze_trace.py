"""Analysis of a routing trace (trace_routing.cpp) for IMPROVEMENTS.md: B3 and what it unlocks.

Usage: python3 analyze_trace.py results/trace-<date> models/UD-Q2_K_XL/*.gguf > report.md

Answers, from real prompts:
  check  router input: does W_router(L) · hc_mixed reproduce ffn_moe_logits? (needed for P1)
  C2     cache hit rate for ~5 GB of experts under LRU, LFU, a static hot set learned on the
         other prompts, and Belady (the optimum, an upper bound) -> MB per token, tok/s ceiling
  P1/P2  how many of layer L+1's experts the router of L+1 guesses from layer L's input
  P3     experts shared with the previous token at the same layer
  D1     union of experts over 2 / 3 consecutive tokens (cost of verifying a draft)
  Q1     how much router weight the first k experts carry; bytes saved by weight thresholds
  A5     distinct experts per layer during prefill vs prompt length
Generated tokens are what decoding speed depends on; prompt tokens only warm the caches.
"""
import collections, heapq, sys

import numpy as np

import gguf_layout

N_EXP, K, EXPERT_MB = 512, 10, 1.76
CACHE = 2900          # experts that fit in ~5.1 GB
SSD_GBPS = 4.5        # random reads, bench_ssd.py
DT = {"i32": np.int32, "f32": np.float32, "f16": np.float16}


def load(d):
    idx = [l.rstrip("\n").split("\t") for l in open(f"{d}/index.tsv")][1:]
    bins = {}
    rows = collections.defaultdict(list)  # (prompt, phase, step, layer, kind) -> [records]
    for kind, p, ph, st, L, ne0, ne1, ne2, typ, off, nb in idx:
        if kind not in bins:
            bins[kind] = np.memmap(f"{d}/{kind}.bin", dtype=np.uint8, mode="r")
        a = np.frombuffer(bins[kind][int(off):int(off) + int(nb)], dtype=DT[typ])
        rows[(int(p), int(ph), int(st), int(L), kind)].append(a.reshape(int(ne1) * int(ne2), int(ne0)))
    return rows


def tokens_of(rows, kind, pick=-1):
    """Per kind: list of (prompt, phase, position-in-sequence) and array [tokens, layers, ...]."""
    keys = sorted({k[:3] for k in rows if k[4] == kind})
    layers = sorted({k[3] for k in rows if k[4] == kind})
    meta, data = [], []
    for p, ph, st in keys:
        per_layer = [rows[(p, ph, st, L, kind)][pick] for L in layers]  # [tokens, ne0] each
        # llama.cpp computes the last layer of a prompt batch for its last token only (the only
        # output it needs): shorter layers hold the last k positions; the rest is filled -1 / nan.
        n = max(x.shape[0] for x in per_layer)
        for t in range(n):
            meta.append((p, ph, t if ph == 0 else st))
            row = []
            for x in per_layer:
                k = x.shape[0]
                fill = -1 if x.dtype.kind == "i" else np.nan
                row.append(x[t - (n - k)] if t >= n - k else np.full(x.shape[1], fill, x.dtype))
            data.append(np.stack(row))
    return meta, np.array(data), layers


def router_weights(shards, layers):
    loc = gguf_layout.locate(shards)
    W = {}
    for L in layers:
        path, off, dims, typ = loc[f"blk.{L}.ffn_gate_inp.weight"]
        assert typ == "F32" and dims == [2560, N_EXP], (typ, dims)
        W[L] = np.fromfile(path, dtype=np.float32, count=2560 * N_EXP, offset=off).reshape(N_EXP, 2560)
    return W


def simulate(stream, policy, cap, freq_rank=None):
    """stream: list of per-token lists of (layer, expert). Returns hits, total (generated only)."""
    hits = total = 0
    if policy == "belady":
        nxt, pos = {}, {}
        flat = [(i, key) for i, tok in enumerate(stream) for key in tok[1]]
        for j in range(len(flat) - 1, -1, -1):
            pos[j] = nxt.get(flat[j][1], 1 << 60); nxt[flat[j][1]] = j
        cache, heap = {}, []
        for j, (i, key) in enumerate(flat):
            gen = stream[i][0]
            if key in cache:
                hits += gen
            elif len(cache) >= cap:
                while True:
                    neg, k2 = heapq.heappop(heap)
                    if cache.get(k2) == -neg:
                        del cache[k2]; break
            total += gen
            cache[key] = pos[j]; heapq.heappush(heap, (-pos[j], key))
        return hits, total
    if policy == "static":
        hot = set(freq_rank[:cap])
        for gen, keys in stream:
            for key in keys:
                hits += gen and key in hot; total += gen
        return hits, total
    if policy == "lru":
        cache = collections.OrderedDict()
        for gen, keys in stream:
            for key in keys:
                total += gen
                if key in cache:
                    hits += gen
                    cache.move_to_end(key)
                    continue
                if len(cache) >= cap:
                    cache.popitem(last=False)
                cache[key] = True
        return hits, total
    # lfu (no ageing): evict the least used cached key, ties -> least recently used.
    # Lazy heap: an entry is valid only if it matches the key's current (count, tick).
    count, last, cache, heap, tick = collections.Counter(), {}, set(), [], 0
    for gen, keys in stream:
        for key in keys:
            tick += 1
            total += gen
            count[key] += 1
            last[key] = tick
            if key in cache:
                hits += gen
            else:
                while len(cache) >= cap:
                    c, t, k2 = heapq.heappop(heap)
                    if k2 in cache and count[k2] == c and last[k2] == t:
                        cache.discard(k2)
                cache.add(key)
            heapq.heappush(heap, (count[key], tick, key))
    return hits, total


def main(d, shards):
    rows = load(d)
    meta, topk, layers = tokens_of(rows, "ffn_moe_topk")
    _, wts, _ = tokens_of(rows, "ffn_moe_weights_norm")
    _, logits, _ = tokens_of(rows, "ffn_moe_logits")
    gen = np.array([ph == 1 for _, ph, _ in meta])
    gi = np.where(gen)[0]
    prompts = sorted({p for p, _, _ in meta})
    nL = len(layers)
    print(f"# Routing trace `{d}`\n")
    print(f"{len(prompts)} prompts, {(~gen).sum()} prompt tokens, {gen.sum()} generated tokens, {nL} MoE layers.\n")

    # --- router input check -------------------------------------------------------------
    print("## Router input check\n")
    W = router_weights(shards, layers)
    hc_kind = [k for k in {k[4] for k in rows} if k not in ("ffn_moe_topk", "ffn_moe_weights_norm", "ffn_moe_logits")]
    x = None
    if hc_kind:
        counts = collections.Counter(len(v) for k, v in rows.items() if k[4] == hc_kind[0])
        print(f"`{hc_kind[0]}` records per (token batch, layer): {dict(counts)}")
        for pick in range(max(counts)):
            _, xs, _ = tokens_of(rows, hc_kind[0], pick)
            s = gi[:200]  # generated tokens: every layer present
            pred = np.einsum("tld,led->tle", xs[s], np.stack([W[L] for L in layers]))
            err = np.abs(pred - logits[s]).max() / np.abs(logits[s]).max()
            print(f"- record #{pick}: max relative error vs ffn_moe_logits {err:.2e}")
            if err < 1e-3:
                x = xs
        print(f"\nRouter input {'found' if x is not None else 'NOT found'}.\n")
    order = np.argsort(-logits[gi], axis=2)[:, :, :K]
    same = np.mean([set(a) == set(b) for a, b in zip(order.reshape(-1, K), topk[gi].reshape(-1, K))])
    print(f"top-10 of ffn_moe_logits equals ffn_moe_topk for {same:.1%} of (token, layer) — "
          f"{'no selection bias' if same > .999 else 'selection uses something besides the logits'}.\n")

    # --- C2: cache ------------------------------------------------------------------------
    print("## C2. Expert cache (generated tokens; prompt tokens only warm the cache)\n")
    per_prompt = collections.defaultdict(list)
    for i, (p, ph, pos) in enumerate(meta):
        per_prompt[p].append((ph == 1, [(L, int(e)) for L in range(nL) for e in topk[i, L] if e >= 0]))
    stream = [tok for p in prompts for tok in per_prompt[p]]
    counts = {p: collections.Counter(key for _, keys in per_prompt[p] for key in keys) for p in prompts}

    def static(cap):  # hot set learned on the other prompts only (leave-one-out), then frozen
        h = t = 0
        for p in prompts:
            c = sum((counts[q] for q in prompts if q != p), collections.Counter())
            a, b = simulate(per_prompt[p], "static", cap, [k for k, _ in c.most_common()])
            h += a; t += b
        return h, t

    print(f"Capacity {CACHE} experts ≈ {CACHE * EXPERT_MB / 1024:.1f} GB ({CACHE / (N_EXP * nL):.0%} of all experts).\n")
    print("| policy | hit rate | MB read per token | tok/s ceiling at 4.5 GB/s |\n|---|---|---|---|")
    full_mb = K * nL * EXPERT_MB
    for pol in ("lru", "lfu", "static", "belady"):
        h, t = static(CACHE) if pol == "static" else simulate(stream, pol, CACHE)
        rate = h / t
        mb = full_mb * (1 - rate)
        print(f"| {pol} | {rate:.1%} | {mb:.0f} | {SSD_GBPS * 1024 / mb:.1f} |")
    print(f"\nWithout a cache: {full_mb:.0f} MB per token → {SSD_GBPS * 1024 / full_mb:.1f} tok/s.\n")
    print("Hit rate vs cache size:\n\n| experts | GB | LRU | LFU | static | Belady |\n|---|---|---|---|---|---|")
    for cap in (1000, 2000, 2900, 4000, 6000):
        r = [simulate(stream, pol, cap) for pol in ("lru", "lfu")] + [static(cap), simulate(stream, "belady", cap)]
        print(f"| {cap} | {cap * EXPERT_MB / 1024:.1f} | " + " | ".join(f"{h / t:.1%}" for h, t in r) + " |")

    freq = np.zeros((nL, N_EXP))
    for i in np.where(gen)[0]:
        for L in range(nL):
            freq[L, topk[i, L]] += 1
    share = np.sort(freq, axis=1)[:, ::-1].cumsum(axis=1) / freq.sum(axis=1, keepdims=True)
    print("\nPopularity: share of a layer's selections taken by its most used experts (mean over layers):\n")
    print("| top experts per layer | " + " | ".join(str(n) for n in (10, 30, 60, 120, 256)) + " |\n|" + "---|" * 6)
    print("| share | " + " | ".join(f"{share[:, n - 1].mean():.0%}" for n in (10, 30, 60, 120, 256)) + " |\n")

    # --- P1/P2/P3: prefetch -----------------------------------------------------------------
    print("## P1 / P2. Next-layer prediction (generated tokens)\n")
    if x is not None:
        print("| lookahead | guess top-10: correct of 10 | guess top-20: recall of the 10 |\n|---|---|---|")
        for ahead in (1, 2, 3):
            c10 = c20 = n = 0
            for L in range(nL - ahead):
                s = x[gi, L] @ W[layers[L + ahead]].T
                g = np.argsort(-s, axis=1)
                for t_, row in enumerate(topk[gi, L + ahead]):
                    real = set(row.tolist())
                    c10 += len(real & set(g[t_, :10].tolist())); c20 += len(real & set(g[t_, :20].tolist())); n += 1
            print(f"| L+{ahead} | {c10 / n:.2f} | {c20 / n / K:.0%} |")
    else:
        print("Skipped: router input not identified.\n")
    print("\n## P3. Experts shared with the previous token (same layer, generated tokens)\n")
    sh = [len(set(topk[i, L]) & set(topk[i - 1, L])) for i in gi if i > 0 and meta[i - 1][0] == meta[i][0]
          for L in range(nL)]
    print(f"Mean shared: {np.mean(sh):.2f} of 10 (random choice would give {K * K / N_EXP:.2f}).\n")

    # --- D1 ---------------------------------------------------------------------------------
    print("## D1. Experts needed to verify a draft (union over consecutive generated tokens)\n")
    print("| tokens | union per layer | vs independent |\n|---|---|---|")
    for w in (2, 3, 4):
        u = [len(set(np.concatenate([topk[i - j, L] for j in range(w)]).tolist()))
             for i in gi if i >= w - 1 and all(meta[i - j][0] == meta[i][0] and meta[i - j][1] == 1 for j in range(w))
             for L in range(nL)]
        print(f"| {w} | {np.mean(u):.1f} | {np.mean(u) / (K * w):.0%} of {K * w} |")

    # --- Q1 ---------------------------------------------------------------------------------
    print("\n## Q1. Router weight concentration (generated tokens)\n")
    ws = -np.sort(-wts[gi].reshape(-1, K), axis=1)
    cum = ws.cumsum(axis=1).mean(axis=0)
    print("| first k experts | " + " | ".join(str(k) for k in range(1, 11)) + " |\n|" + "---|" * 11)
    print("| mean weight share | " + " | ".join(f"{c:.2f}" for c in cum) + " |\n")
    print("| rule | experts read per (token, layer) | bytes saved |\n|---|---|---|")
    for thr in (0.01, 0.02, 0.03, 0.05):
        kept = (ws >= thr).sum(axis=1).mean()
        print(f"| drop weight < {thr} | {kept:.2f} | {1 - kept / K:.0%} |")
    for target in (0.8, 0.9, 0.95):
        kept = (np.minimum((ws.cumsum(axis=1) < target).sum(axis=1) + 1, K)).mean()
        print(f"| keep until sum ≥ {target} | {kept:.2f} | {1 - kept / K:.0%} |")

    # --- A5 ---------------------------------------------------------------------------------
    print("\n## A5. Prefill: distinct experts per layer\n")
    print("| prompt | tokens | distinct experts per layer (mean) | uniform-choice expectation |\n|---|---|---|---|")
    for p in prompts:
        pi = [i for i, (q, ph, _) in enumerate(meta) if q == p and ph == 0]
        n = len(pi)
        full = [L for L in range(nL) if (topk[pi, L] >= 0).all()]  # the last layer has 1 token
        dist = np.mean([len(set(topk[pi, L].ravel().tolist())) for L in full])
        exp = N_EXP * (1 - (1 - K / N_EXP) ** n)
        print(f"| {p} | {n} | {dist:.0f} | {exp:.0f} |")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2:])
