#!/usr/bin/env python3
"""Compare captured Hermes requests (probe-requests.jsonl): main turn1 vs turn2 deep-diff."""
import json

reqs = [json.loads(l)["body"] for l in open("/Users/nurma/.hermes/probe-requests.jsonl", encoding="utf-8")]
print(f"{len(reqs)} requests captured")
for i, r in enumerate(reqs):
    print(f"req{i}: keys={sorted(r.keys())} reasoning_effort={r.get('reasoning_effort')} "
          f"stream={r.get('stream')} stream_options={r.get('stream_options')} resp_fmt={r.get('response_format')} "
          f"tools={len(r.get('tools') or [])} msgs={[(m.get('role'), sorted(m.keys())) for m in r.get('messages') or []]}")

a, b = reqs[0], reqs[2]  # main turn1 vs main turn2
print("\nMAIN turn1 vs MAIN turn2:")
print("  top-level equal except messages:", {k: a.get(k) == b.get(k) for k in set(a) | set(b) if k != "messages"})
sa, sb = a["messages"][0]["content"], b["messages"][0]["content"]
print(f"  system equal: {sa == sb} (len {len(sa)} vs {len(sb)})")
if sa != sb:
    for i, (x, y) in enumerate(zip(sa, sb)):
        if x != y:
            print(f"  system first diff at char {i}: ...{sa[max(0,i-60):i+60]!r} VS {sb[max(0,i-60):i+60]!r}")
            break
print(f"  user1 equal: {a['messages'][1] == b['messages'][1]}")
print(f"  turn2 assistant msg: {b['messages'][2]}")
print(f"  tools equal: {a.get('tools') == b.get('tools')}")
