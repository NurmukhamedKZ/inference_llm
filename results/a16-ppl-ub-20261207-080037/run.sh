#!/bin/zsh
cd /Users/nurma/vscode_projects/inference_llm/.claude/worktrees/task-A16-prefill-overlap
for spec in "g18ub2048:LLAMA_EXPERT_STREAM=8|-ub 2048 -b 4096" "g18ub4096:LLAMA_EXPERT_STREAM=8|-ub 4096 -b 4096" "ahead4096:LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1|-ub 4096 -b 4096" "noengine4096:A16_UNUSED=1|-ub 4096 -b 4096"; do
  n=${spec%%:*}; r=${spec#*:}; e=${r%%|*}; f=${r#*|}
  env ${=e} LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 llama.cpp/build/bin/llama-perplexity -m models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf -f data/quality.txt -c 4096 ${=f} --chunks 1 -t 4 -lm mmap --no-repack -ngl 0 > results/a16-ppl-ub-20261207-080037/$n.log 2>&1
  echo $? > results/a16-ppl-ub-20261207-080037/$n.exit
done
touch results/a16-ppl-ub-20261207-080037/done
