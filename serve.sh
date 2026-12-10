#!/bin/zsh
# OpenAI-compatible server for agents (pi); context CTX=N (default 65536, KV ~25 KiB/token) on Qwen4-35B-A3B uncensored Q4_K_M (B10): llama-server from the fork with our engine, under heavy.sh
# (holds the lock while it runs - stop it before any benchmark). Usage: ./serve.sh [-o] [port=8080]
# G18: LLAMA_EXPERT_STREAM=4 - chosen experts pread in 4 threads for a prompt batch (A1), F_RDADVISE for one
# token (A2); LLAMA_PIN_CORE=1 - the core mlocked (C1); -ub 4096 - a prompt reads the experts once per 4096
# tokens (A6, A16). A16: LLAMA_EXPERT_AHEAD=1 - the next layer's experts are read while Metal computes the
# current one. GGML_BF16_NEON=1 (G9): NEON bf16 dot for the hc_* matmuls, ~+23% generation. A11 no WILLNEED at load, G16 E-core helpers, G8 core on Metal for prompt batches.
# B12: LLAMA_EXPERT_SLOTS=1 - a prompt reads experts straight into two Metal buffers (~1 GB wired during prefill
# only) instead of copying them there; prefill of a 2k / 8k prompt +42% / +19%.
# -o: the old mode (before G18: no expert stream, no slots, no pinned core, -ub 512), for A/B.
cd ${0:A:h}
engine=(LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_EXPERT_SLOTS=1 LLAMA_PIN_CORE=1 GGML_BF16_NEON=1) ub=4096
[[ ${1:-} == -o ]] && { engine=() ub=512; shift; }
D=results/server-$(date +%Y%m%d-%H%M%S); mkdir -p $D
print "log: $D/server.log"
exec env $engine LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 ./heavy.sh llama.cpp/build/bin/llama-server \
  -m models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf \
  -lm mmap --no-repack -ngl 0 -t 4 -c ${CTX:-65536} -np 1 -b 4096 -ub $ub --jinja --reasoning-budget 0 \
  --host 127.0.0.1 --port ${1:-8080} >> $D/server.log 2>&1
