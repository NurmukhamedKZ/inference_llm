# inference_llm: running a mixture-of-experts model that is bigger than your RAM

Run **Qwen4-35B-A3B** (36 GB at `Q4_K_M`, ~3B parameters active per token) on a **16 GB machine** by streaming the
experts from SSD and keeping only the hot part in memory. Two supported tracks:

| Track | Hardware | Engine | Quick start |
|---|---|---|---|
| **Apple** | Apple Silicon Mac, 16 GB | our [llama.cpp fork](https://github.com/NurmukhamedKZ/llama.cpp/tree/inference-llm) (Metal) | [below](#apple-silicon) |
| **Windows + NVIDIA** | Windows 10/11, NVIDIA GPU (12 GB VRAM tested), 16 GB RAM | stock llama.cpp CUDA, or [Strata](https://github.com/Niko1221/Strata) with our tuned config | [below](#windows--nvidia) |

Both expose an **OpenAI-compatible API and a web chat** on `http://127.0.0.1:8080`.
Русская версия: [README.ru.md](README.ru.md).

> The model is an *uncensored* (refusal-ablated) variant of Qwen4-35B-A3B,
> [OpenUncensored/Qwen4-35B-A3B-Uncensored-GGUF](https://huggingface.co/OpenUncensored/Qwen4-35B-A3B-Uncensored-GGUF).
> It does not refuse requests; you are responsible for how you use it.

## Results

All numbers are from one machine per track, so treat them as ballpark. Prompts are real text, not synthetic.

**MacBook Air M4, 16 GB** (our full stack vs. the same fork with the streaming engine switched off, `ENGINE=0`; the baseline still carries three small patches. Unpatched llama.cpp measured 1.84 tok/s decode in one noisy run):

| Stage | Baseline (`ENGINE=0`) | This repo | Gain |
|---|---|---|---|
| Decode, 256 tokens × 3 prompts | 4.94 tok/s | **~10.7 tok/s** | ×2.2 |
| Prefill, 2k-token prompt | 14.0 tok/s (146 s to first token) | **~124 tok/s** (17 s) | ×8.9 |
| Prefill, 8k-token prompt | 13.1 tok/s (624 s) | **~119 tok/s** (69 s) | ×9.1 |

Some of these series ran with a little swap in the background; a fully clean run of the whole stack is still on the todo list
(details and caveats in [IMPROVEMENTS.md](IMPROVEMENTS.md), Russian).

**Windows PC, i5-10400F + RTX 3060 12 GB + 16 GB RAM** (single runs on an interactive PC, not medians; the Strata rows used exactly the config
that `setup-strata.ps1` generates, with both the model and `trunk40.gguf` on a SATA SSD):

| Engine | Stage / situation | Tokens | Time | Speed |
|---|---|---|---|---|
| llama.cpp CUDA, `-ngl 20` | prefill | 2036 | ~46 s | 44.3 tok/s |
| llama.cpp CUDA, `-ngl 20` | decode | 128 | ~10.6 s | 12.1 tok/s |
| Strata + our config | prefill | 2059 | 36.8 s | 56.0 tok/s |
| Strata + our config | decode, first request after start (cold expert cache) | 128 | ~11 s | ~11 tok/s |
| Strata + our config | decode, short replies | – | – | 16–17 tok/s |
| Strata + our config | **decode, repeat request (warm expert cache)** | 128 | 4.1 s | **31.2 tok/s** (37.8 with the same config minus `--kv-grow`) |
| Strata + our config | **decode, best turn of a real session (96.6% cache hit)** | 402 | 10 s | **48.9 tok/s** |
| Strata + our config | decode, tool call at ~67k context | 495 | 138 s | 5.5 tok/s |

So **30–40+ tok/s is what you get once the expert cache is warm** (same topic, repeated or follow-up requests); a cold start or a
very long context is several times slower. The first ~20–40 tokens after a cold start are slower (the expert cache is still adapting); the first request after a server
restart also re-reads the whole prompt. Full write-up: [docs/strata-windows-session-2026-12-14.md](docs/strata-windows-session-2026-12-14.md) (Russian).

## Apple Silicon

Needs an Apple Silicon Mac with 16 GB RAM, Xcode command line tools, `cmake`, `git`, and ~40 GB free disk.

```bash
git clone https://github.com/NurmukhamedKZ/inference_llm && cd inference_llm
scripts/setup-mac.sh      # clones + builds our llama.cpp fork (Metal), downloads and verifies the 36 GB model
scripts/run-mac.sh        # starts the server on http://127.0.0.1:8080
```

`run-mac.sh` is tuned on a MacBook Air M4 (4 performance + 6 efficiency cores). On another chip set
`THREADS=<performance cores> ECORES=<efficiency cores>`. Other knobs: `CTX` (context, default 32768), `PORT`, `MODEL`,
`ENGINE=0` (turn the streaming engine off to reproduce the baseline column above).

## Windows + NVIDIA

Download the model first (resumable, SHA-256 checked, ~40 GB free needed):

```powershell
git clone https://github.com/NurmukhamedKZ/inference_llm; cd inference_llm
.\scripts\get_model.ps1 -Dest C:\models\Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf   # use an SSD, see the note below
```

**Option 1 — simplest: stock llama.cpp with CUDA.** Qwen4 support is upstream since build b13171, so a
[release](https://github.com/ggml-org/llama.cpp/releases) with CUDA is enough, no fork needed:

```powershell
llama-server.exe -m C:\models\Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf -ngl 20 -c 16384 -t 6 --jinja --port 8080
```

`-ngl 20` is what fits a 12 GB card at `-c 16384` (VRAM ~11.3 of 12 GB); fewer layers on a smaller card. Set `-t` to your physical core count.

**Option 2 — fastest we have: Strata with our tuned config.** [Strata](https://github.com/Niko1221/Strata) (MIT) is a streaming
engine with a closed CUDA component. Stock `strata launch` does **not** recognise this model, so `setup-strata.ps1` builds the
files it needs from the GGUF (about 6 minutes, ~23 GB extra disk) and writes our tuned `run-config.json`
(resident RAM expert tier, int8 KV cache, learned expert profile, lookup speculation).

1. Install Strata Terminal and its CUDA engine (`strata update`) following the Strata project's instructions. Tested with Terminal/engine **0.1.79**, CUDA 13 build (needs a recent NVIDIA driver).
2. ```powershell
   .\windows\setup-strata.ps1 -Model C:\models\Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf -DataDir C:\Strata-qwen4
   .\windows\run-strata.ps1 -DataDir C:\Strata-qwen4      # keep this window open; web UI at http://127.0.0.1:8080/
   ```

Notes:
- **Keep the model and `-DataDir` on an SSD.** Cache misses are read from `trunk40.gguf` and the original GGUF; on a hard disk
  decode will be much slower than the numbers above (we did not measure that layout). (`C:` is just an example; you need ~60 GB free on the drive.)
- The default context is 100000, the value all our numbers were measured with. RAM gets tight on 16 GB at very long contexts
  (watch the pagefile); lower it with `-Context 32768` if the PC starts swapping.
- Strata starts in *thinking* mode, so a tiny `max_tokens` can be spent entirely on thinking and return an empty answer.
- The expert profile (`expert-profile-learned.bin`) keeps learning from your sessions and is saved back to `-DataDir`, so speed
  after the first sessions can differ from ours, which came from a profile trained on our own prompts.

## Use the server

```bash
curl http://127.0.0.1:8080/v1/chat/completions -H 'Content-Type: application/json' \
  -d '{"model":"qwen4","messages":[{"role":"user","content":"Hello!"}],"max_tokens":256}'
```

Any OpenAI-compatible client works (set the base URL to `http://127.0.0.1:8080/v1`). Recommended sampling without thinking:
`temperature 0.7, top_p 0.8, top_k 20, presence_penalty 1.5`.

## How it works

The model has 256 experts per layer and uses 8 per token, about 0.6 GB per token out of 36 GB. The page cache holds the hot
experts; the rest come from SSD. The fork adds, each behind an environment variable and **off by default**:

| Patch | What it does |
|---|---|
| G18 `LLAMA_EXPERT_STREAM`, `LLAMA_PIN_CORE` | parallel `pread` of the chosen experts for a prompt batch, read-advice for one token, pinned non-expert core |
| A16 `LLAMA_EXPERT_AHEAD` | reads the next layers' experts while the current layer computes |
| B12 `LLAMA_EXPERT_SLOTS` | prompt batches read experts straight into Metal buffers instead of copying |
| G9 `GGML_BF16_NEON` | NEON bf16 dot product for the small residual-mixing matmuls |
| G16 `GGML_ECORES`, G8 `GGML_SCHED_OFFLOAD_ACCEL`, A11 | efficiency-core helpers, GPU offload of the core for big batches, no read-ahead at load |

Quality policy: system-level changes (I/O, caching, scheduling) must give the same logits; anything that changes the math is
measured with paired perplexity (`--chunks 8`) and top-1 agreement against reference logits, inside a shared budget of
+3% PPL and ≥ 90% top-1.

## Repository map

| Path | What |
|---|---|
| `scripts/`, `windows/` | the quick-start scripts above |
| `IMPROVEMENTS.md` | every speed idea with status, numbers and verdict (Russian) |
| `serve.sh`, `bench_*.sh`, `stream_bench.cpp`, `trace_routing.cpp`, … | the measurement tooling used to produce those numbers |
| `results/` | raw logs and summaries of every measurement, see [results/README.md](results/README.md) |
| `docs/` | session reports and task specs (Russian); `docs/agents/` and `docs/tasks/` are internal workflow notes, safe to skip |
| `CLAUDE.md` | working notes for the AI coding agents that did much of this work (Russian) |

## Credits and licenses

This repo: [MIT](LICENSE). Built on [llama.cpp](https://github.com/ggml-org/llama.cpp) (MIT), [Strata](https://github.com/Niko1221/Strata) (MIT),
Qwen4-35B-A3B (Apache-2.0, Qwen team) and the uncensored GGUF by OpenUncensored.
