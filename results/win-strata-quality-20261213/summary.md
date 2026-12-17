# Strata vs stock llama.cpp — greedy quality probe (2026-12-13)

Question: does Strata engine on our uncensored Q4_K_M (manual prep route) degrade output
vs stock llama.cpp b13171 on the same weights?

Method:
- Strata samples: `results/win-strata-phase1-20261213/greedy_samples.txt` in worktree
  branch `task/Strata-phase1` (coder, /v1/chat/completions, temperature 0,
  reasoning_effort=none, enable_thinking=false, 48 tokens, trace_prompts lines 1-3).
- Stock samples: same 3 prompts, same params, stock b13171 llama-server on Windows
  (`-ngl 20 -c 16384`, run_qwen4_server.bat), temp 0, 48 tokens (`stock_samples.txt` here).
  Server stopped after capture.
- Comparison: retokenize both texts with llama-tokenize (vocab-qwen4), positional token
  match + first divergence. Retokenization is a proxy for generated token IDs.

## Results

| sample | prompt | match | first divergence |
|---|---|---|---|
| 1 sky/Russian | factual | 24/47 (51%) | token 24: Strata «рассеянии Рэлея» vs stock «рассеянии света» (synonym fork; Strata then slips one English word "interacts") |
| 2 lighthouse story EN | creative | 0/48 positional | token 0: Strata adds title "# The Bottle", stock starts "Edmund found…" — both then open with Edmund/bottle wedged between rocks/note inside (semantically near-identical, different wording) |
| 3 sieve Python RU | code | 48/48 (100%) | none — byte-identical incl. truncation point |

Overall positional 72/143 = 50.3% is NOT a quality metric here: after the first
divergence the continuations are different valid texts, so positional match collapses
for reasons unrelated to degradation (sample2).

## Interpretation

- Weights are the same Q4_K_M bytes for experts (prep packs dense part: 80/83 exact,
  3 rounded blk.1 PLE tensors with max err 0.002/0.0005/3e-8). Differences come from
  Strata's own CUDA kernels / expert placement / fp16 KV (same as stock here) — i.e.
  floating-point near-tie flips, not quantization loss.
- Deterministic content (code) reproduces bit-exact over 48 tokens; factual prefix
  matches until a synonym fork; creative text diverges at the first near-tie token
  yet stays on the same scene/protagonist. No coherence collapse anywhere.
- One observed flaw: an English word slip ("interacts") in Strata sample1 at ~token 35,
  after its divergent continuation began. Single instance, cannot attribute firmly.

## Limitation

The project quality budget (PPL --chunks 8 <= +3%, top-1 >= 90% vs reference logits)
cannot be measured on Strata: it exposes no logits/perplexity path. This greedy probe
is a proxy only. Formal certification would need a logits-level comparison, which the
Strata engine does not offer.

## Verdict (probe level)

No evidence of catastrophic quality loss; outputs are the same model's outputs within
numeric noise. Treating this as within-budget is a judgment call for the user, not a
formal budget measurement.
