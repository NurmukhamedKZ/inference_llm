#!/bin/zsh
# G16 review round 1 checks: tokens + step logits 3 x 48 vs base (--force), PPL --chunks 1 (base, ec4, ec4 mmid).
set -u
D=results/g16-r1-20261107-115608; S=/private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-G16-pe-cores/4e213dc3-abfa-4cf8-892a-69ccf11e0df5/scratchpad; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
{ echo "lock: waited ${HEAVY_LOCK_WAITED:-?} s"; echo "fork: $(git -C llama.cpp rev-parse --short HEAD) + $(git -C llama.cpp status --porcelain | wc -l | tr -d ' ') local changes"; background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
B=(build/stream_bench -m $M -p data/trace_prompts.txt --mode hybrid --pin --no-expert-prefetch --rs-view --tpool 50 -n 48 --prompts 1-3)
P=(build/stream_bench -m $M --mode hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ppl data/quality.txt --chunks 1)
for v in base ec4 ec4m; do
  extra=(); [[ $v == ec4 ]] && extra=(--ecores 4); [[ $v == ec4m ]] && extra=(--ecores 4 --ecores-mmid)
  frc=(); [[ $v != base ]] && frc=(--force $D/lg-base.tsv)
  echo "$v start $(date +%T) swap $(sysctl -n vm.swapusage | awk '{print $6}') swapouts $(vm_stat | awk '/Swapouts/ {print $2}')" >> $D/swap.txt
  "${B[@]}" $extra $frc -o $D/lg-$v.tsv --step-logits $S/r1-$v.logits > $D/lg-$v.json 2> $D/lg-$v.stderr
  [[ $v != base ]] && "${B[@]}" $extra -o $D/free-$v.tsv > $D/free-$v.json 2> $D/free-$v.stderr
  "${P[@]}" $extra > $D/ppl1-$v.json 2> $D/ppl1-$v.stderr
done
echo "end $(date +%T) swap $(sysctl -n vm.swapusage | awk '{print $6}') swapouts $(vm_stat | awk '/Swapouts/ {print $2}')" >> $D/swap.txt
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
