#!/bin/zsh
cd /Users/nurma/vscode_projects/inference_llm/.claude/worktrees/task-A16-prefill-overlap
for spec in "base:LLAMA_EXPERT_STREAM=8" "ahead1:LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1" "off:A16_UNUSED=1"; do
  n=${spec%%:*}; e=${spec#*:}
  vm_stat > results/a16-ppl-final-20261207-074910/$n.vm_before
  env ${=e} LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 llama.cpp/build/bin/llama-perplexity -m models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf -f data/quality.txt -c 512 -b 2048 -ub 2048 --chunks 1 -t 4 -lm mmap --no-repack -ngl 0 > results/a16-ppl-final-20261207-074910/$n.log 2>&1
  echo $? > results/a16-ppl-final-20261207-074910/$n.exit; vm_stat > results/a16-ppl-final-20261207-074910/$n.vm_after
done
touch results/a16-ppl-final-20261207-074910/done
