#!/bin/zsh
# G16 checks: tokens + step logits 3 x 48 (base vs --ecores 2, same inputs via --force), PPL --chunks 1,
# then a quick floor peek. ./heavy.sh zsh results/g16-check-20261107-103207/run.sh
set -u
D=results/g16-check-20261107-103207; S=/private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-G16-pe-cores/4e213dc3-abfa-4cf8-892a-69ccf11e0df5/scratchpad; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
{ echo "lock: waited ${HEAVY_LOCK_WAITED:-?} s"; background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
vm_stat > $D/vm_before
B=(build/stream_bench -m $M -p data/trace_prompts.txt --mode hybrid --pin --no-expert-prefetch --rs-view --tpool 50 -n 48 --prompts 1-3)
"${B[@]}" -o $D/lg-base.tsv --step-logits $S/base.logits > $D/lg-base.json 2> $D/lg-base.stderr
"${B[@]}" --ecores 2 -o $D/lg-ec2.tsv --force $D/lg-base.tsv --step-logits $S/ec2.logits > $D/lg-ec2.json 2> $D/lg-ec2.stderr
"${B[@]}" --ecores 2 -o $D/free-ec2.tsv > $D/free-ec2.json 2> $D/free-ec2.stderr
build/stream_bench -m $M --mode hybrid --pin --no-expert-prefetch --rs-view --tpool 50 --ecores 2 --ppl data/quality.txt --chunks 1 > $D/ppl1-ec2.json 2> $D/ppl1-ec2.stderr
for v in base ec2 base ec2; do
  extra=(); [[ $v == ec2 ]] && extra=(--ecores 2)
  n=floor-$v-$(date +%H%M%S); sleep 75
  build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch --rs-view --tpool 50 "${extra[@]}" -n 100 --prompts 1-1 -o $D/$n.tsv > $D/$n.json 2> $D/$n.stderr
  awk -F'\t' '$2 == 1 {print $5 * 1000}' $D/$n.tsv | sort -n | awk -v n=$n '{a[NR] = $1} END {printf "%s median %.1f p10 %.1f p90 %.1f\n", n, a[int(NR/2)+1], a[int(NR*0.1)+1], a[int(NR*0.9)+1]}' | tee -a $D/floor.txt
done
vm_stat > $D/vm_after
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
