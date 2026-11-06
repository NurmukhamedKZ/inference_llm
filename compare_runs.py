"""Compare two stream_bench runs: generated tokens (.tsv, `token` column) and/or the prompts'
last-token logits (--logits-out files).
Usage: python3 compare_runs.py a.tsv b.tsv          tokens: identical prefix length per prompt
       python3 compare_runs.py a.logits b.logits    logits: max |diff|, KL(a||b), same top-1, per prompt
       python3 compare_runs.py --selftest"""
import sys
import numpy as np

N_VOCAB = 248320


def tokens(path):  # {prompt: [token, ...]} of the generation steps
    lines = open(path).read().splitlines()
    head = lines[0].split("\t")
    out = {}
    for line in lines[1:]:
        r = dict(zip(head, line.split("\t")))
        if r["phase"] == "1":
            out.setdefault(int(r["prompt"]), []).append(int(r["token"]))
    return out


def compare_tokens(a, b):  # [(prompt, same prefix, length a, length b)]
    rows = []
    for p in sorted(set(a) | set(b)):
        x, y = a.get(p, []), b.get(p, [])
        same = next((i for i, (u, v) in enumerate(zip(x, y)) if u != v), min(len(x), len(y)))
        rows.append((p, same, len(x), len(y)))
    return rows


def compare_logits(a, b):  # arrays [prompts, vocab] -> [(max |diff|, KL(a||b), same top-1)]
    rows = []
    for x, y in zip(a.astype(np.float64), b.astype(np.float64)):
        px, py = np.exp(x - x.max()), np.exp(y - y.max())
        px, py = px / px.sum(), py / py.sum()
        kl = float(np.sum(px * (np.log(px + 1e-300) - np.log(py + 1e-300))))
        rows.append((float(np.abs(x - y).max()), kl, int(x.argmax()) == int(y.argmax())))
    return rows


def selftest():
    a = {0: [1, 2, 3], 1: [4, 5]}
    assert compare_tokens(a, a) == [(0, 3, 3, 3), (1, 2, 2, 2)]
    assert compare_tokens(a, {0: [1, 9, 3], 1: [4, 5, 6]}) == [(0, 1, 3, 3), (1, 2, 2, 3)]
    assert compare_tokens({0: []}, {0: [7]}) == [(0, 0, 0, 1)]
    x = np.array([[0.0, 1.0, 2.0]])
    assert compare_logits(x, x) == [(0.0, 0.0, True)]
    (d, kl, top), = compare_logits(x, np.array([[0.0, 3.0, 2.0]]))
    assert d == 2.0 and kl > 0 and not top
    print("selftest ok")


if __name__ == "__main__":
    if sys.argv[1] == "--selftest":
        selftest()
    elif sys.argv[1].endswith(".tsv"):
        for p, same, la, lb in compare_tokens(tokens(sys.argv[1]), tokens(sys.argv[2])):
            print(f"prompt {p}: {same} of {la} / {lb} tokens identical" + ("" if same == la == lb else "  DIFFERS"))
    else:
        a, b = (np.fromfile(f, dtype=np.float32).reshape(-1, N_VOCAB) for f in sys.argv[1:3])
        for i, (d, kl, top) in enumerate(compare_logits(a, b)):
            print(f"prompt #{i}: max |diff| {d:.4g}, KL {kl:.3g}, top-1 {'same' if top else 'DIFFERENT'}")
