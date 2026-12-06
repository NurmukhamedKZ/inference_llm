"""B7 / B10: ms per token by group from --op-times (ops.tsv), net of the per-call cost of one-node
compute calls: 41 us for multi-threaded ops (tiny ADD/MUL cost that), 6 us for single-threaded
ones (VIEW/RESHAPE cost that). Usage: python3 groups.py ops.tsv FLOOR_MS"""
import csv, sys, re, collections
OV_MT, OV_ST = 0.041, 0.006
SINGLE = {"VIEW", "RESHAPE", "PERMUTE", "TRANSPOSE", "SCALE", "SIGMOID", "SOFT_MAX", "SUM_ROWS", "CLAMP",
          "SOFTPLUS", "DUP", "REPEAT", "SGN", "ABS", "SQRT"}
def group(op, node, w, typ):
    if op.startswith("HOST"): return "host: graph reuse + inputs + after the graph"
    if op == "MUL_MAT_ID": return f"matmul experts ({typ})"  # Qwen4: gate/up q4_K, down q4_K/q6_K
    if op == "MUL_MAT":
        if w == "output.weight": return "matmul output (vocab)"
        if w.startswith("ple_"): return "matmul n-gram (ple_key/value)"
        if w.startswith("hc_"): return "matmul hc_* (gated residual)"
        if "shexp" in w: return "matmul shared expert"
        if w.startswith("ffn_gate_inp"): return "matmul router"
        if w.startswith("indexer"): return "matmul sparse-attn indexer"
        if w in ("attn_q.weight", "attn_k.weight", "attn_v.weight", "attn_output.weight"): return "matmul attention"
        if w.startswith(("attn_qkv", "attn_gate", "ssm_")): return "matmul DeltaNet"
        return f"matmul other ({w})"
    if op in ("GATED_DELTA_NET", "SSM_CONV") or "conv" in node or "cache_s" in node or "cache_r" in node or "cache_s" in w or "cache_r" in w or "state" in node or "delta" in node: return "DeltaNet ops (+ state copies)"
    if op in ("FLASH_ATTN_EXT", "LIGHTNING_INDEXER", "TOP_K", "TOP_K_MASK", "ROPE", "SET_ROWS") or "indexer" in node or "cur" in node.lower(): return "attention ops (FA, indexer, rope, KV)"
    if op.startswith("DSV4_HC") or "hc_" in node or "hc_" in w: return "hc_* ops"
    if op == "RMS_NORM": return "norms"
    if "moe" in node or "moe" in w or op == "ARGSORT": return "MoE routing/combine ops"
    if op in SINGLE and op in ("VIEW", "RESHAPE", "PERMUTE", "TRANSPOSE"): return "empty ops (views)"
    return "other elementwise"
g = collections.defaultdict(lambda: [0.0, 0.0, 0.0])
for r in csv.DictReader(open(sys.argv[1]), delimiter="\t"):
    c, ms, mb = float(r["calls_per_tok"]), float(r["ms_per_tok"]), float(r["weight_mb_per_tok"])
    net = ms if r["op"].startswith("HOST") else max(ms - c * (OV_ST if r["op"] in SINGLE else OV_MT), 0)
    k = group(r["op"], r["node"], r["weight"], r["type"])
    g[k][0] += c; g[k][1] += net; g[k][2] += mb
floor = float(sys.argv[2]); tot = sum(v[1] for v in g.values())
print(f"| group | nodes/token | ms/token (net) | % of floor {floor:.0f} | weight MB/token | GB/s |\n|---|---|---|---|---|---|")
for k, (c, ms, mb) in sorted(g.items(), key=lambda x: -x[1][1]):
    print(f"| {k} | {c:.0f} | {ms:.1f} | {100*ms/floor:.0f}% | {mb:.0f} | {mb/ms if mb and ms else 0:.0f} |")
print(f"| **sum of nodes** | {sum(v[0] for v in g.values()):.0f} | **{tot:.1f}** | {100*tot/floor:.0f}% | {sum(v[2] for v in g.values()):.0f} | |")
print(f"| **rest: barriers/imbalance, thread start/join, callback** | | **{floor-tot:.1f}** | {100*(floor-tot)/floor:.0f}% | | |")
