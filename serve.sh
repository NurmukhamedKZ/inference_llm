#!/bin/zsh
# OpenAI-compatible server for agents (pi): llama-server from the fork with our env patches, under heavy.sh
# (holds the lock while it runs - stop it before any benchmark). Usage: ./serve.sh [port=8080]
# A11 no WILLNEED at load, G16 E-core helpers, G8 core on Metal for prompt batches.
# Not our best engine: no hybrid hints / pinned core (those live in stream_bench) - generation ~2-2.5 tok/s.
cd ${0:A:h}
D=results/server-$(date +%Y%m%d-%H%M%S); mkdir -p $D
print "log: $D/server.log"
LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 exec ./heavy.sh llama.cpp/build/bin/llama-server \
  -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf \
  -lm mmap --no-repack -ngl 0 -t 4 -c 32768 -np 1 -ub 512 --jinja --reasoning-budget 0 \
  --host 127.0.0.1 --port ${1:-8080} >> $D/server.log 2>&1
