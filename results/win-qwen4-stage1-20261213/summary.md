# Windows Qwen4 Stage 0+1: baseline + config sweep (2026-12-13)

Hardware: i5-10400F, 16 GB RAM, RTX 3060 12 GB, C: Apacer AS340 SATA SSD (model on C:), D: HDD (binaries/logs).
Model: Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf, SHA-256 verified vs HF.
Binary: upstream llama.cpp b13171 CUDA 12.4 (stock, no fork patches).

## llama-bench screening (dummy tokens, -t 6)

pp512/tg32, r=1: base(-ngl99 -ncmoe99) 31.9/4.84; ngl8 29.7/5.41; ngl16 25.2/7.36;
ngl20 55.0/10.33; ngl24 43.3/10.59; ngl28 51.9/9.62; ngl32 60.4/9.02; ngl99 OOM
(cudaMalloc 20628 MiB failed).

pp2048/tg64, r=3 medians: base3 121.4/11.36; ngl20 296.8/11.75; ngl20+fa-on 294.3/11.87;
ngl20+ub4096 191.4/11.92.

Caveat: sequential configs share the OS page cache (base tg 4.84 cold -> 11.36 warm) and
dummy-token prefill is inflated; treat as screening only. Raw jsonl in this directory.

## Server A/B (real prompts) — the decision numbers

data/long_prompts.txt line 1 (2036 prompt tokens) + 128 generated, /completion,
temperature 0, cache_prompt=false, warmup prompt before each measured run,
server restarted per config, order base->ngl20 then ngl20->base. ctx 8192, -t 6.
Full log: ab.log.

| config | prefill t/s (2 rounds) | decode t/s (2 rounds) | wall s |
|---|---|---|---|
| base -ngl 99 -ncmoe 99 | 15.13 / 16.38 | 15.31 / 15.97 | 143.0 / 132.5 |
| -ngl 20 | 43.93 / 44.61 | 12.12 / 12.15 | 56.9 / 56.2 |

Prefill +2.8x with ngl20; decode -22% vs base (GPU/CPU split overhead per token
suspected). For 2k-prompt + short-generation chat, ngl20 total wall is ~2.5x better.
For tiny prompt + very long generation, base decode would win.

## Adopted UI server config

D:\llama-pc\run_qwen4_server.bat: -ngl 20 -c 16384 -t 6 --host <tailscale-ip> --port 8080
(no -ncmoe, no -ub override; ub4096 and fa-on showed no dummy-bench gain).
Loaded OK at ctx 16384; VRAM 11293/12288 MiB (nvidia-smi after health 200).
URL from Mac: http://<tailscale-ip>:8080

## Not done in Stage 1

- ctx 16384 vs AB ctx 8192 not separately A/B'd (VRAM headroom ~1 GB at 16k).
- Cold-start numbers (first run after reboot, cold page cache) are far worse
  (first-ever server test: 1.42 t/s decode).
- Quality-affecting levers (top-k, expert requant) untouched — need user sign-off
  with PPL/top-1 per project rules.
- Fork port (expert stream/ahead/slots, pinned hot-expert cache) = Stage 3.
