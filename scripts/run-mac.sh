#!/bin/bash
# Run the OpenAI-compatible server (web chat at http://127.0.0.1:8080) with the full engine stack:
# G18 expert streaming + A16 read-ahead + B12 Metal expert slots + G9 NEON bf16 + G16 E-core helpers + G8.
# Tuned on a MacBook Air M4 (4 performance + 6 efficiency cores, 16 GB). On other chips try THREADS=<P-cores>
# ECORES=<E-cores>. Extra arguments are passed to llama-server. Env: MODEL, CTX, PORT, THREADS, ECORES, BIN.
# ENGINE=0 switches off the expert streaming / read-ahead / slots / pinned core / bf16 (the baseline the README compares against;
# it still has the small A11, G16, G8 patches).
set -euo pipefail
cd "$(dirname "$0")/.."

MODEL=${MODEL:-models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf}
BIN=${BIN:-llama.cpp/build/bin/llama-server}
CTX=${CTX:-32768} PORT=${PORT:-8080} THREADS=${THREADS:-4} ECORES=${ECORES:-4}

[[ -x $BIN ]]   || { echo "no server binary at $BIN - run scripts/setup-mac.sh first"; exit 1; }
[[ -f $MODEL ]] || { echo "no model at $MODEL - run scripts/get_model.sh"; exit 1; }
(( $(sysctl -n hw.memsize) >= 15*1024*1024*1024 )) || echo "warning: less than 16 GB RAM, expect heavy swapping"

engine=(LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_EXPERT_SLOTS=1 LLAMA_PIN_CORE=1 GGML_BF16_NEON=1)
ub=4096
[[ ${ENGINE:-1} == 0 ]] && { engine=(); ub=512; }

# -lm mmap + --no-repack + -ngl 0: weights stay in the page cache, never copied to anonymous memory (no swap)
exec env ${engine[@]+"${engine[@]}"} LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=$ECORES GGML_SCHED_OFFLOAD_ACCEL=1 "$BIN" -m "$MODEL" -lm mmap --no-repack -ngl 0 -t "$THREADS" -c "$CTX" \
  -np 1 -b 4096 -ub "$ub" --jinja --reasoning-budget 0 --host 127.0.0.1 --port "$PORT" "$@"
