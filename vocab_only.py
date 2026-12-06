#!/usr/bin/env python3
"""Vocab-only GGUF (metadata, zero tensors) from a model's header, for llama-tokenize without the weights.
Usage: python3 vocab_only.py <model.gguf> <out.gguf>   (reads only the header, never the whole file)"""
import struct, sys
from gguf_layout import R

src, dst = sys.argv[1:3]
limit = 32 << 20
while True:
    head = open(src, 'rb').read(limit)
    r = R(head)
    try:
        r.o = 8
        nt, nkv = r.u('Q'), r.u('Q')
        for _ in range(nkv): r.s(); r.val(r.u('I'))
        break
    except (struct.error, IndexError):
        assert len(head) == limit, 'truncated header'
        limit *= 2
open(dst, 'wb').write(head[:8] + struct.pack('<QQ', 0, nkv) + head[24:r.o])
print(f'{dst}: {nkv} keys, {r.o} bytes')
