#!/bin/zsh
# G10 checks + floor A/B, then the G9 paired perplexity (--ubatch 8: the CPU generation path).
# ./heavy.sh zsh results/g10-20261107-005006/run.sh
set -u
D=results/g10-20261107-005006; S=/private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-B7-floor-profile/2f2c1267-de6a-4e13-994a-6ea7ea44964b/scratchpad/g9; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
{ background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
B=(build/stream_bench -m $M -p data/trace_prompts.txt --mode hybrid --pin --no-expert-prefetch -n 48 --prompts 1-3)
"${B[@]}" -o $D/lg-base.tsv --step-logits $S/g10-base.logits > $D/lg-base.json 2> $D/lg-base.stderr
"${B[@]}" --rs-view -o $D/lg-view.tsv --step-logits $S/g10-view.logits > $D/lg-view.json 2> $D/lg-view.stderr
build/stream_bench -m $M --mode hybrid --pin --no-expert-prefetch --rs-view --ppl data/quality.txt --chunks 1 > $D/ppl1-view.json 2> $D/ppl1-view.stderr
for i in 1 2 3; do for v in base view; do
  extra=(); [[ $v == view ]] && extra=(--rs-view)
  n=floor-$i-$v; sleep 75
  build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch "${extra[@]}" -n 100 --prompts 1-1 -o $D/$n.tsv > $D/$n.json 2> $D/$n.stderr
  awk -F'\t' '$2 == 1 {print $5 * 1000}' $D/$n.tsv | sort -n | awk -v n=$n '{a[NR] = $1} END {printf "%s median %.1f p10 %.1f p90 %.1f\n", n, a[int(NR/2)+1], a[int(NR*0.1)+1], a[int(NR*0.9)+1]}' | tee -a $D/floor.txt
done; done
for v in base neon; do
  extra=(); [[ $v == neon ]] && extra=(--bf16-neon)
  build/stream_bench -m $M --mode hybrid --pin --no-expert-prefetch "${extra[@]}" --ubatch 8 --ppl data/quality.txt --chunks 8 > $D/ppl8-ub8-$v.json 2> $D/ppl8-ub8-$v.stderr
done
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
