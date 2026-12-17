#!/usr/bin/env python3
"""Strata probe client (2026-12-14): same protocol as bench_phase1.py, plus
per-chunk arrival timestamps so first-tokens ramp can be measured.
Jobs (temp 0, reasoning off, streamed):
  common: long-1, long-2 (identical prompt -> prompt-cache reuse test),
          short-1 (trace1), short-2 (trace2, new topic)
  teach:  common + trace3..trace10 short jobs + save-trigger tiny job
          (used with --expert-profile-save to teach the adaptive tier)
"""
import argparse, json, time, urllib.request, urllib.error

BASE = "http://127.0.0.1:8080"
PROMPT_DIR = r"D:\Strata-data\uncensored\prompts"


def read_lines(path):
    out = []
    for line in open(path, encoding="utf-8"):
        line = line.rstrip("\n")
        if line and not line.startswith("#"):
            out.append(line.replace("\\n", "\n"))
    return out


def chat(prompt, max_tokens, timeout=1800, messages=None):
    body = {"model": "strata", "stream": True, "max_tokens": max_tokens, "temperature": 0,
            "reasoning_effort": "none", "chat_template_kwargs": {"enable_thinking": False},
            "messages": messages if messages is not None else [{"role": "user", "content": prompt}]}
    req = urllib.request.Request(BASE + "/v1/chat/completions", data=json.dumps(body).encode(),
                                 headers={"Content-Type": "application/json"})
    t0 = time.perf_counter(); first = None; text = []; usage = None; timings = None; err = None
    chunks = []          # (t_rel_s, piece_len) per content-bearing SSE chunk
    try:
        with urllib.request.urlopen(req, timeout=timeout) as r:
            for raw in r:
                line = raw.decode("utf-8", "replace").strip()
                if not line.startswith("data:"):
                    continue
                d = line[5:].strip()
                if d == "[DONE]":
                    break
                try:
                    j = json.loads(d)
                except ValueError:
                    continue
                if j.get("error"):
                    err = str(j["error"])[:500]
                for ch in j.get("choices") or []:
                    dl = ch.get("delta") or {}
                    piece = dl.get("content") or ""
                    if piece:
                        now = time.perf_counter() - t0
                        if first is None:
                            first = now
                        chunks.append((round(now, 4), len(piece)))
                        text.append(piece)
                if j.get("usage"):
                    usage = j["usage"]
                if j.get("timings"):
                    timings = j["timings"]
    except urllib.error.HTTPError as e:
        err = f"HTTP {e.code}: {e.read()[:400]!r}"
    except Exception as e:
        err = repr(e)[:400]
    total = time.perf_counter() - t0
    return {"ttft_s": None if first is None else round(first, 3), "total_s": round(total, 3),
            "text": "".join(text), "usage": usage, "timings": timings, "err": err,
            "chunks": chunks[:256]}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--set", choices=["common", "teach", "convo", "convolong"], default="common")
    ap.add_argument("--out", required=True)
    args = ap.parse_args()
    long_p = read_lines(PROMPT_DIR + r"\long_prompts.txt")
    trace_p = read_lines(PROMPT_DIR + r"\trace_prompts.txt")
    if args.set in ("convo", "convolong"):
        # Realistic agent pattern: each turn resends full history + one new user msg.
        # convolong: base prompt repeated x7 (~14k tokens) to probe checkpoint size limits.
        out = open(args.out, "w", encoding="utf-8")
        base = trace_p[0] if args.set == "convo" else long_p[0] * 7
        hist = [{"role": "user", "content": base}]
        turns = ["Добавь ещё один интересный факт по теме.", "И ещё один, короткий."]
        texts = []
        for i, follow in enumerate([None] + turns):
            msgs = hist if follow is None else hist + [{"role": "user", "content": follow}]
            label = f"convo-{i+1}"
            print(f"START {label} msgs={len(msgs)}", flush=True)
            r = chat("", 64, messages=msgs)
            texts.append(r["text"])
            row = {"label": label, "max_tokens": 64, "ttft_s": r["ttft_s"], "total_s": r["total_s"],
                   "err": r["err"], "usage": r["usage"], "timings": r["timings"],
                   "n_chunks": len(r["chunks"]), "chunks": r["chunks"], "text": r["text"]}
            out.write(json.dumps(row, ensure_ascii=False) + "\n"); out.flush()
            slim = {k: row[k] for k in ("label", "ttft_s", "total_s", "err", "usage", "timings", "n_chunks")}
            print(json.dumps(slim, ensure_ascii=False), flush=True)
            hist = msgs + [{"role": "assistant", "content": r["text"]}]
        out.close()
        print("DONE", flush=True)
        return
    jobs = [("long-1", long_p[0], 128), ("long-2", long_p[0], 128),
            ("short-1", trace_p[0], 128), ("short-2", trace_p[1], 128)]
    if args.set == "teach":
        for i in range(2, min(10, len(trace_p))):
            jobs.append((f"teach-{i+1}", trace_p[i], 96))
        jobs.append(("save-trigger", trace_p[0], 8))
    out = open(args.out, "w", encoding="utf-8")
    for label, prompt, n in jobs:
        print(f"START {label} chars={len(prompt)} max_tokens={n}", flush=True)
        r = chat(prompt, n)
        row = {"label": label, "max_tokens": n, "ttft_s": r["ttft_s"], "total_s": r["total_s"],
               "err": r["err"], "usage": r["usage"], "timings": r["timings"],
               "n_chunks": len(r["chunks"]), "chunks": r["chunks"], "text": r["text"]}
        out.write(json.dumps(row, ensure_ascii=False) + "\n"); out.flush()
        slim = {k: row[k] for k in ("label", "ttft_s", "total_s", "err", "usage", "timings", "n_chunks")}
        print(json.dumps(slim, ensure_ascii=False), flush=True)
    out.close()
    print("DONE", flush=True)


if __name__ == "__main__":
    main()
