#!/usr/bin/env python3
"""Cut data/quality.txt into the 8 x 512-token chunks llama-perplexity -c 512 scores, one text file each,
for bmoe-cli --ppl-list --ppl-skip 256 (scores positions 256..510, as llama-perplexity does).
Run from the repo root: python3 ppl_chunks.py <out dir>"""
import os, subprocess, sys
sys.path.insert(0, 'llama.cpp/gguf-py')
from gguf import GGUFReader

out = os.path.abspath(sys.argv[1]); os.makedirs(out, exist_ok=True)
TOK = ['llama.cpp/build/bin/llama-tokenize', '-m', 'data/vocab-qwen4.gguf', '--ids', '--log-disable', '-f']
ids_of = lambda f: [int(x) for x in subprocess.check_output(TOK + [f], text=True).strip().strip('[]').split(',')]

field = GGUFReader('data/vocab-qwen4.gguf').fields['tokenizer.ggml.tokens']
vocab = [bytes(field.parts[i]).decode() for i in field.data]
# GPT-2 byte <-> unicode table
bs = list(range(33, 127)) + list(range(161, 173)) + list(range(174, 256))
cs = bs[:]; n = 0
for b in range(256):
    if b not in bs: bs.append(b); cs.append(256 + n); n += 1
byte_of = {chr(c): b for b, c in zip(bs, cs)}
decode = lambda ids: b''.join(bytes(byte_of[c] for c in vocab[i]) if all(c in byte_of for c in vocab[i]) else vocab[i].encode() for i in ids)

ids = ids_of('data/quality.txt')
files = []
for i in range(8):
    want = ids[i * 512:(i + 1) * 512]
    f = f'{out}/chunk{i}.txt'; open(f, 'wb').write(decode(want)); files.append(f)
    got = ids_of(f)
    same = sum(a == b for a, b in zip(got, want))
    print(f'chunk {i}: {len(got)} tokens, {same}/512 identical in place')
    assert abs(len(got) - 512) <= 4, 'chunk does not round-trip'
open(f'{out}/list.txt', 'w').write('\n'.join(files) + '\n')
