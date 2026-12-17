# Strata probe 2026-12-14 — learned profile + prompt-cache + resident tier (Windows PC)

Полный отчёт сессии (решения, Hermes, KV, текущее состояние): `docs/strata-windows-session-2026-12-14.md`.

Engine: strata-q4-lite 0.1.79 (cuda13), RTX 3060 12GB, i5-10400F, 16GB RAM.
All sessions: temp0, reasoning off, ctx100000, `--expert-cache auto --prefill 4096 --kv fp16 --spec 2`.
Jobs: long-1/long-2 = identical 2059-tok prompt ×128 tok; short-1/short-2 = trace prompts 1-2 ×128 tok.
Raw: results-{A,B,C,A2,C2,D}.jsonl (chunk timestamps), serve-{A,B,C,A2,C2,D}.out (hit%),
results-A2-convo.jsonl, results-A2-convolong.jsonl. Analysis: analyze_probe.py, analyze_profiles.py
(learned vs uniform STRP). Server foreground-SSH launched via start-*.cmd (detached/SSH-session
launches die on disconnect — Start-Process and schtasks both failed, foreground ssh works).

## Sessions

| Sess | Config | Order in boot | long-1 dec | long-2 dec | short-1 dec | short-2 dec |
|---|---|---|---|---|---|---|
| A | uniform profile, mmap | 1st (post-overnight) | 6.9 | 27.3 | 13.7 | 15.9 |
| B | uniform + profile-save | 2nd | 2.1 | 4.8 | 4.2 | 4.6 |
| C | learned profile, mmap | 3rd | 2.4 | 4.7 | 4.3 | 5.0 |
| A2 | uniform, mmap | 1st (post-reboot) | 6.8 | 23.7 | 14.8 | 13.9 |
| C2 | learned, mmap | 2nd | 2.4 | 4.6 | 4.3 | 5.1 |
| D | learned + `--resident-experts` | 3rd | 7.3 | 16.9 | 12.9 | 16.6 |

Decode tok/s (engine timings). Prefill tok/s long-1: A 51.8, B 49.1, C 48.4, A2 50.2, C2 47.8, D 28.8.
Short-prompt prefill (42 tok): A 8.1s, A2 7.5s, B 22.1s, C/C2 22.2-22.3s, D 5.6s.

## Findings

1. **Session-order state effect (mmap mode)**: first server session after boot/idle is ~3x faster
   decode + short-prefill than subsequent sessions at *identical* hit% (A vs B hit% literally
   identical 73.8/87.6/86.4/87.3; miss *cost* differs). Sampled during slow session C2: C: SSD
   ~257-280 MB/s reads, queue 2, GPU 100% P2 in decode, page faults 19k/s with 0 pages/sec from
   disk paging; MsMpEng CPU delta ~0-1s (Defender ruled out as CPU hog during jobs; RTP on, no
   trunk exclusions). Consistent with OS page-cache holding trunk hot pages in state-1 and being
   thrashed (by prefills streaming experts) in later states. Hypothesis mechanism, disk counters verified.
2. **`--resident-experts` (D) removes the state dependence** for decode/short prefill (RAM-pinned
   complement, page-locked where possible). Cost: long prefill drops 49→28.8 tok/s (TTFT 72s vs ~42s
   on 2059-tok prompt). Tradeoff to confirm at 14k prompt lengths.
3. **Learned profile works but is a small effect alone**: first-request hit% 77.4-78.7% (learned)
   vs 73.8% (uniform ID-order, experts 0-107). Later jobs converge ~87% in all sessions via adaptive
   swaps. Learned STRP verified: top-4318 spans all 256 expert IDs, 95-118/layer, overlap with
   uniform top-4318 = 1756/4318. Engine `--expert-profile-save` generated it (periodic, 1min in B);
   `make_profile.py` does not exist on the Windows terminal tree. Caveat: trained only on
   trace_prompts (8 prompts); production should keep saving from real usage.
4. **Prompt cache engages**: identical 2059 prompt → cached 2054, TTFT 40s→0.53s (A). Growing
   conversation (real agent pattern): turn2 105/129 cached, turn3 192/211. 14k-token base prompt
   (14275 tok): turn2 14338/14362 cached, TTFT 137s→2.9s. So engine-side reuse works at 14k;
   the overnight full re-reads (~155s per turn in serve-live.out) must come from the client side
   (prefix mutation between turns and/or checkpoint eviction by interleaved requests) — TBD,
   needs the user's client/request shape.
5. **Intra-request ramp persists in all configs**: median chunk interval chunks1-20 vs 41-100
   ratio 1.8-2.25 (A/A2/C/D), i.e. first tokens ~2x slower than steady within every request.
   Not fixed by learned profile or resident tier. Candidates: adaptive swap learning during the
   request, GPU clock ramp after idle gaps (GPU sampled P8 210MHz idle / P2 1890MHz in decode;
   P5 480MHz during prefill), draft overhead early (long-1 draft 6/1 accepted in all sessions).

## Caveats

- Single run per session (probe, not ≥3-median series). PC interactive (Firefox/Chrome running;
  sampled CPU low during jobs).
- B/C/A2/C2 comparisons confounded by session order until D; A vs A2 replication (post-boot fast)
  supports the state effect over config effects for mmap sessions.
- No quality measurement (Strata exposes no logits/PPL path; greedy outputs coherent in all jobs,
  scripts' texts in JSONLs).

## Recommended production config (E, pending user approval)

Live run-config args += learned profile path (instead of uniform 40x256), `--resident-experts`,
`--expert-profile-save <same learned path>` (10-min default) so the profile keeps learning from
real sessions. Keep ctx100000/kv fp16/spec2. Then: (a) verify long-prefill tradeoff at 14k,
(b) diagnose client-side 14k re-reads, (c) ≥3-repeat median series vs current config.

## Addendum 2026-12-14 evening — Hermes 14k re-reads SOLVED (config E applied live)

Captured real Hermes (Mac, ~/.hermes, provider qwen-win -> Tailscale :8080) traffic via a local
logging proxy (proxy.py, requests in probe-requests.jsonl, analyze_requests.py):
main turns have byte-identical system (21,597 chars) and tools; between EVERY main turn Hermes
sends an auxiliary session_title request (system 942 chars, non-stream). Replay proof on engine
(replay.py, captured bodies): turn2 immediately after turn1 → cached 16057/16112, 14.7s;
same turn2 after ONE aux request → cached 0, 180.3s. Engine-side fixes FAILED: config F
(prompt-cache 12, conversation slots 8/mib 8192, min-free 512) and config G (+prompt-cache-tail,
every 4096) both still cached=0 after aux — parked-conversation resume is single-slot in 0.1.79.
Fix applied on Hermes side instead: `auxiliary.title_generation.enabled: false` in
~/.hermes/config.yaml (backup .bak-pretitlemfix-20261214; code: agent/title_generator.py:186-189).
User test after Hermes restart (new chat, same 2 messages): engine log serve-G.out shows turn2
`reading the prompt: 16,120 of 16,124 tokens, 2 s` (instant resume), done 342 tok in 26s,
and NO aux done-line between turns (previously 8tok/16s every turn). Titles now derived/instant.
Config E was applied to the live Windows run-config.json before this (backup
run-config.json.bak-20261214-preE; learned file = expert-profile-learned.bin, keeps saving).
ZeroClaw evaluated as fallback (OpenAI-compat endpoint supported) — not needed.

Open: intra-request first-20-tokens ramp (~2x, all configs); resident-mode long-prefill tradeoff
(28.8 vs ~49 tok/s @2059tok) at real 14k lengths; ≥3-repeat median series for E vs pre-E.

## Addendum 2 — ramp experiments (H/I/K/L) and prefill (M), 2026-12-14 evening

Ramp shape (analyze_ramp.py buckets 1-5/6-10/11-20/21-40/41-100 chunk intervals, ms):
gradual decay over ~40 chunks in all adapt-on sessions; long-1 early intervals alternate
long/short (swap rounds every 2). Results (decode tok/s long-1/long-2/short-1/short-2):
- H `--adapt-every 0`: 5.9/24.7/7.1/11.4 — long-2 buckets FLAT [21,19,24,25,37]ms: ramp GONE,
  but short-1 hit% falls 86.4→33.9 and steady -45% on new topics. Ramp = swap-round stalls.
- I `--expert-cache-per-layer`: 6.0/18.6/11.0/16.5, hit% +3pts first req, long-1 early buckets
  WORSE than D [393,310,493,...]. Rejected.
- K `--adapt-swaps 384`: 6.6/15.0/15.2/13.4 — ramp compressed on long-1, worse early on long-2. Rejected.
- L `--adapt-async 1`: 7.6/14.2/7.9/16.2 but long prefill crashed to 19.6 tok/s, ramp persists. Rejected.
Verdict: ramp is the price of in-request cache learning; no flag removes it while keeping the
new-topic benefit. Mitigation in production: learned profile keeps training on real usage
(--expert-profile-save in E), so swap demand shrinks for the user's real topics over time.

Prefill in resident mode (M = E + env STRATA_PREFILL_CPU_SHARE=0):
2059tok prefill 34.8 tok/s (D resident 28.8, mmap ~49); 14k convolong turn1 77.0 tok/s
(mmap A2: 104.3) — resident penalty at 14k ≈ -26%, paid once per conversation thanks to
prompt-cache reuse. Decode longs best-of-day (10.3/21.1). Adopted: live run-config.json now
= M (backup run-config.json.bak-20261214-preM). Single-run probes (±30% noise caveat);
≥3-repeat median series still owed before calling E/M final vs pre-probe config.

## Addendum 3 — KV tests N/O/P (2026-12-14 evening, all on learned+resident+share0 base M)

Decode tok/s (long-1/long-2/short-1/short-2), long-1 prefill tok/s, hit% long-1/long-2:
- M fp16 baseline: 10.3/21.1/10.1/13.3, prefill 34.8, hit 81.1/87.6
- N +`--kv-grow`: 8.9/23.5/16.7/16.9, prefill 53.0, hit 75.0/87.7
- O `--kv int8`: 12.4/37.8/19.0/20.2, prefill 49.4, hit 78.6/91.6
- P int8+grow: 11.2/31.2/16.2/16.9, prefill 56.0, hit 78.9/91.2
Idle VRAM used ~same 11.1GB in all (expert cache auto-expands into freed KV space).
Ramp ratio (early/steady buckets) unchanged ~2x in O/P, but absolute early intervals ~2x
smaller than M (O long-2 first bucket 51ms vs M 133ms) — slots from freed KV (int8 KV
@100k ≈2GB vs fp16 ≈4GB) raise hit% and cut miss cost; swap learning itself unchanged.
Texts: long-1 greedy prefix identical across M/N/O/P; shorts coherent (near-tie wording diffs).
int8 KV is compute-changing; no logits/PPL path on Strata to certify vs project budget —
judged by greedy probe + engine setup-default-is-int8 precedent. P recommended for live
config pending user approval (backup preP), single-run noise ±30% caveat stands.
