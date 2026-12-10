#!/bin/zsh
# B12: perplexity with and without the expert slots must match bit for bit
cd /Users/nurma/vscode_projects/inference_llm/.claude/worktrees/task-B12-prefill-slots
D=results/b12-ppl-20261210-232235
M=models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf
for spec in "off-512:B12=0|-c 512 -b 512 -ub 512 --chunks 4" "slots-512:LLAMA_EXPERT_SLOTS=1|-c 512 -b 512 -ub 512 --chunks 4" "nocache-512:LLAMA_EXPERT_SLOTS=2|-c 512 -b 512 -ub 512 --chunks 4" "off-4096:B12=0|-c 4096 -b 4096 -ub 4096 --chunks 1" "slots-4096:LLAMA_EXPERT_SLOTS=1|-c 4096 -b 4096 -ub 4096 --chunks 1"; do
  n=${spec%%:*}; r=${spec#*:}; e=${r%%|*}; f=${r#*|}
  vm_stat > $D/$n.vm_before
  env LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 ${=e} LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 LLAMA_EXPERT_STATS=1 llama.cpp/build/bin/llama-perplexity -m $M -f data/quality.txt ${=f} -t 4 -lm mmap --no-repack -ngl 0 > $D/$n.log 2>&1
  echo $? > $D/$n.exit; vm_stat > $D/$n.vm_after
  echo "$n: exit $(cat $D/$n.exit) $(grep -E '^\[|^[0-9]+\.[0-9]+' $D/$n.log | tail -1) swapouts $(( ($(awk '/^Swapouts/ {print int($2)}' $D/$n.vm_after) - $(awk '/^Swapouts/ {print int($2)}' $D/$n.vm_before)) * 16384 / 1000000 )) MB"
done
