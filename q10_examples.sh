#!/bin/zsh
# Q10: the same 3 prompts (data/trace_prompts.txt 1,2,4; greedy, 160 tokens, reasoning off) with 8 / 7 / 6 experts per token, one server per variant.
# Usage: ./heavy.sh zsh q10_examples.sh results/q10-examples-<date>
set -u
D=$1; mkdir -p $D; cd ${0:A:h}
M=models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf
for n in 8 7 6; do
  GGML_BF16_NEON=1 LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 \
    llama.cpp/build/bin/llama-server -m $M -lm mmap --no-repack -ngl 0 -t 4 -c 4096 -np 1 -ub 2048 --port 8093 \
    --override-kv qwen4exp.expert_used_count=int:$n > $D/server$n.log 2>&1 &
  pid=$!
  until curl -sf localhost:8093/health >/dev/null; do sleep 2; kill -0 $pid 2>/dev/null || { echo "server $n died" >&2; exit 1; }; done
  for i in 1 2 4; do
    p=$(grep -v '^#' data/trace_prompts.txt | sed -n ${i}p | sed 's/\\n/\n/g')
    python3 -I - "$p" > $D/n$n.p$i.json <<'PY'
import json, sys, urllib.request
p = sys.argv[1]
full = "<|im_start|>system\nReasoning effort is set to off<|im_end|>\n<|im_start|>user\n" + p + "<|im_end|>\n<|im_start|>assistant\n<think>\n\n</think>\n\n"
r = urllib.request.urlopen(urllib.request.Request("http://localhost:8093/completion", json.dumps({"prompt": full, "n_predict": 160, "temperature": 0, "cache_prompt": False}).encode(), {"Content-Type": "application/json"}), timeout=600)
j = json.load(r); print(json.dumps({"prompt": p, "content": j["content"], "tg": j["timings"]["predicted_per_second"]}, ensure_ascii=False))
PY
  done
  kill $pid; wait $pid 2>/dev/null; sleep 5
done
