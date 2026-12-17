#!/usr/bin/env python3
"""Replay captured Hermes bodies against Strata directly: [0,2,1,2]
turn1 -> turn2 (no aux between) -> aux -> turn2 again. Prints cached_tokens per replay."""
import json, time, urllib.request

BASE = "http://<tailscale-ip>:8080"
reqs = [json.loads(l)["body"] for l in open("/Users/nurma/.hermes/probe-requests.jsonl", encoding="utf-8")]

def post(body, label):
    req = urllib.request.Request(BASE + "/v1/chat/completions", data=json.dumps(body).encode(),
                                 headers={"Content-Type": "application/json"})
    t0 = time.perf_counter(); usage = None; err = None; ntok = 0
    try:
        with urllib.request.urlopen(req, timeout=1800) as r:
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
                    err = str(j["error"])[:300]
                if j.get("usage"):
                    usage = j["usage"]
                for ch in j.get("choices") or []:
                    if (ch.get("delta") or {}).get("content"):
                        ntok += 1
    except Exception as e:
        err = repr(e)[:300]
    dt = time.perf_counter() - t0
    print(f"{label}: {dt:.1f}s chunks={ntok} usage={usage} err={err}", flush=True)

import sys
seq = [(0, "R1-turn1"), (1, "R-aux-title"), (2, "R2-turn2-AFTER-AUX")] if len(sys.argv) > 1 else \
      [(0, "R1-turn1"), (2, "R2-turn2-NO-AUX"), (1, "R3-aux-title"), (2, "R4-turn2-AFTER-AUX")]
for idx, label in seq:
    post(reqs[idx], label)
print("DONE")
