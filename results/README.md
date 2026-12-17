# results/

Raw evidence behind every number in [IMPROVEMENTS.md](../IMPROVEMENTS.md) (Russian). One directory per measurement run,
named `<kind>-<YYYYMMDD>-<HHMMSS>` (or `<task>-<date>`). Not meant to be read top to bottom.

| Prefix | What it is |
|---|---|
| `server-bench-*` | decode / prefill / time-to-first-token through `llama-server` (`bench_server.sh`) — the headline metrics |
| `stream-*` | runs of our `stream_bench` engine harness, one mode per file (`bench_stream.sh`) |
| `quality-*`, `*-ppl-*` | perplexity and top-1 / KL against reference logits (`bench_quality.sh`); `quality-base-qwen4*` are the references |
| `llama-*` | plain llama.cpp baselines (`bench_llama.sh`) |
| `server-*`, `pi-e2e-*` | server logs and end-to-end agent sessions |
| `win-*` | Windows PC measurements: `win-qwen4-stage1-*` (stock llama.cpp CUDA), `win-strata-probe-*` (Strata, probes A–P), `win-strata-quality-*` |
| `trace*` | expert routing traces used to study caching |
| `Qwen3.8-Flash-Next-*` | archive: the previous, larger model |

Every run directory has a `summary.md` (or `meta.txt` with the exact command, environment and binary used). Raw `*.bin`,
`*.kld` and `*.logits` files are git-ignored. Rebuild a summary with `python3 bench_summary.py results/<dir>`.

Speeds are reported with stage, token count, time and tok/s. Many runs are single shots on an interactive machine; where a
series is dirty (swap, background load) the summary says so.
