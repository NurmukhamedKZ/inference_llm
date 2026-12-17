#!/usr/bin/env python3
"""Compare uniform vs learned STRP profiles: header, first pairs, ID/layer
distribution of the first 4318 ranked pairs (the auto cache size at ctx8192)."""
import struct, sys
from collections import Counter

def read_strp(path):
    data = open(path, "rb").read()
    assert data[:4] == b"STRP", data[:4]
    ver, nl, ne, slots, nrank = struct.unpack_from("<5I", data, 4)
    pairs = [struct.unpack_from("<HH", data, 24 + 4 * i) for i in range(nrank)]
    return (ver, nl, ne, slots, nrank), pairs

def describe(name, path):
    hdr, pairs = read_strp(path)
    top = pairs[:4318]
    experts = Counter(e for _, e in top)
    layers = Counter(l for l, _ in top)
    print(f"{name}: header={hdr} total_bytes={24 + 4 * len(pairs) + 40 * 256 * 4}")
    print(f"  first 10 pairs: {pairs[:10]}")
    print(f"  top4318: distinct experts={len(experts)} min/max expert id={min(experts)}-{max(experts)}")
    print(f"  top4318: top10 experts={experts.most_common(10)}")
    print(f"  top4318: per-layer min/max={min(layers.values())}-{max(layers.values())} layers_present={len(layers)}")
    print(f"  top4318: slots with expert<=107: {sum(1 for _, e in top if e <= 107)}")
    return pairs

uni = describe("uniform", sys.argv[1])
learned = describe("learned", sys.argv[2])
top_u = set(uni[:4318]); top_l = set(learned[:4318])
print(f"overlap top4318 uniform vs learned: {len(top_u & top_l)} / 4318")
print(f"learned==uniform bytes-identical order: {uni == learned}")
