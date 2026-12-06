"""Print a GGUF model's tensor layout from shard headers only (no weights needed).

Usage: python3 gguf_layout.py shard1.gguf [shard2.gguf ...]
Works on truncated files as long as the header (metadata + tensor infos) is present.
Answers the engine-design questions: bytes per expert, what must stay pinned.
"""
import collections, re, struct, sys

# ggml type id -> (block elements, bytes per block)
GGML = {0: (1, 4), 1: (1, 2), 6: (32, 22), 8: (32, 34), 10: (256, 84), 11: (256, 110), 12: (256, 144),
        13: (256, 176), 14: (256, 210), 16: (256, 66), 17: (256, 74), 18: (256, 98),
        19: (256, 50), 20: (32, 18), 21: (256, 110), 22: (256, 82), 23: (256, 136),
        29: (256, 56), 30: (1, 2), 39: (32, 17)}
NAMES = {0: "F32", 1: "F16", 6: "Q5_0", 8: "Q8_0", 10: "Q2_K", 11: "Q3_K", 12: "Q4_K", 13: "Q5_K",
         14: "Q6_K", 16: "IQ2_XXS", 17: "IQ2_XS", 18: "IQ3_XXS", 19: "IQ1_S", 20: "IQ4_NL",
         21: "IQ3_S", 22: "IQ2_S", 23: "IQ4_XS", 29: "IQ1_M", 30: "BF16", 39: "MXFP4"}
SCALAR = {0: "B", 1: "b", 2: "H", 3: "h", 4: "I", 5: "i", 6: "f", 7: "?", 10: "Q", 11: "q", 12: "d"}


class R:
    def __init__(self, b): self.b, self.o = b, 0
    def u(self, f):
        v = struct.unpack_from("<" + f, self.b, self.o)[0]; self.o += struct.calcsize(f); return v
    def s(self):
        n = self.u("Q"); v = self.b[self.o:self.o + n].decode(errors="replace"); self.o += n; return v
    def val(self, t):
        if t == 8: return self.s()
        if t == 9:
            et, n = self.u("I"), self.u("Q")
            return [self.val(et) for _ in range(n)]
        return self.u(SCALAR[t])


def read(path, limit=32 << 20):
    """Parse the header only: read `limit` bytes, double it if the header is longer.
    Never read the whole file - shards are tens of GB (that pushed the Mac into 27 GB of swap)."""
    with open(path, "rb") as f:
        head = f.read(limit)
    try:
        return _parse(path, head)
    except (struct.error, IndexError, UnicodeDecodeError):
        if len(head) < limit:
            raise
        return read(path, limit * 2)


def _parse(path, head):
    r = R(head)
    assert r.b[:4] == b"GGUF", path
    r.o = 8
    nt, nkv = r.u("Q"), r.u("Q")
    meta = {}
    for _ in range(nkv):
        k = r.s(); v = r.val(r.u("I"))
        meta[k] = v if not isinstance(v, list) or len(v) < 16 else f"[{len(v)} items]"
    tensors = []
    for _ in range(nt):
        name = r.s(); dims = [r.u("Q") for _ in range(r.u("I"))]; t = r.u("I"); r.u("Q")
        n = 1
        for d in dims: n *= d
        be, bb = GGML.get(t, (1, 0))
        tensors.append((name, dims, NAMES.get(t, f"type{t}"), n * bb // be, n))
    return meta, tensors


def locate(paths):
    """{tensor name: (file, absolute byte offset, dims, type name)} from the shards' headers."""
    out = {}
    for path in paths:
        limit = 32 << 20
        while True:
            with open(path, "rb") as f:
                r = R(f.read(limit))
            try:
                r.o = 8
                nt, nkv = r.u("Q"), r.u("Q")
                align = 32
                for _ in range(nkv):
                    k = r.s(); v = r.val(r.u("I"))
                    if k == "general.alignment":
                        align = v
                infos = []
                for _ in range(nt):
                    name = r.s(); dims = [r.u("Q") for _ in range(r.u("I"))]; t = r.u("I"); off = r.u("Q")
                    infos.append((name, dims, NAMES.get(t, f"type{t}"), off))
                break
            except (struct.error, IndexError, UnicodeDecodeError):
                limit *= 2
        start = -(-r.o // align) * align
        for name, dims, typ, off in infos:
            out[name] = (path, start + off, dims, typ)
    return out


if __name__ == "__main__":
    meta, tensors = {}, []
    for p in sys.argv[1:]:
        m, t = read(p); meta.update(m); tensors += t
    arch = meta.get("general.architecture")
    for k, v in meta.items():
        if k.startswith(f"{arch}.") and not isinstance(v, str) or k == "general.architecture":
            print(f"{k} = {v}")
    groups = collections.defaultdict(lambda: [0, 0, 0, set()])  # bytes, params, count, types
    for name, dims, typ, nbytes, n in tensors:
        g = groups[re.sub(r"blk\.\d+\.", "blk.N.", name)]
        g[0] += nbytes; g[1] += n; g[2] += 1; g[3].add(typ)
    total = sum(g[0] for g in groups.values())
    print(f"\n{len(tensors)} tensors, {sum(g[1] for g in groups.values())/1e9:.1f}B params, {total/1e9:.1f} GB")
    print(f"{'tensor (all layers)':<42}{'GB':>8}{'params B':>10}  types")
    for k, (b, n, c, ts) in sorted(groups.items(), key=lambda x: -x[1][0]):
        print(f"{k:<42}{b/1e9:>8.2f}{n/1e9:>10.2f}  {','.join(sorted(ts))} x{c}")
    for name, dims, typ, nbytes, n in tensors:
        if name.startswith("blk.0.") and "exps" in name:
            print(f"  {name} dims={dims} {typ}: per expert {nbytes / dims[-1] / 1e6:.2f} MB")
