#!/bin/zsh
# G16 final code checks: tokens + step logits 3 x 48 vs base (same inputs via --force), PPL --chunks 1.
# ./heavy.sh zsh results/g16-final-20261107-113831/run.sh
set -u
D=results/g16-final-20261107-113831; S=/private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-G16-pe-cores/4e213dc3-abfa-4cf8-892a-69ccf11e0df5/scratchpad; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
{ echo "lock: waited ${HEAVY_LOCK_WAITED:-?} s"; background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
vm_stat > $D/vm_before
B=(build/stream_bench -m $M -p data/trace_prompts.txt --mode hybrid --pin --no-expert-prefetch --rs-view --tpool 50 -n 48 --prompts 1-3)
"${B[@]}" -o $D/lg-base.tsv --step-logits $S/f-base.logits > $D/lg-base.json 2> $D/lg-base.stderr
"${B[@]}" --ecores 4 -o $D/lg-ec4.tsv --force $D/lg-base.tsv --step-logits $S/f-ec4.logits > $D/lg-ec4.json 2> $D/lg-ec4.stderr
"${B[@]}" --ecores 6 --ecores-mmid -o $D/lg-ec6m.tsv --force $D/lg-base.tsv --step-logits $S/f-ec6m.logits > $D/lg-ec6m.json 2> $D/lg-ec6m.stderr
"${B[@]}" --ecores 4 -o $D/free-ec4.tsv > $D/free-ec4.json 2> $D/free-ec4.stderr
"${B[@]}" --ecores 6 --ecores-mmid -o $D/free-ec6m.tsv > $D/free-ec6m.json 2> $D/free-ec6m.stderr
for v in ec4 ec6m; do
  extra=(--ecores 4); [[ $v == ec6m ]] && extra=(--ecores 6 --ecores-mmid)
  build/stream_bench -m $M --mode hybrid --pin --no-expert-prefetch --rs-view --tpool 50 $extra --ppl data/quality.txt --chunks 1 > $D/ppl1-$v.json 2> $D/ppl1-$v.stderr
done
vm_stat > $D/vm_after
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
