#!/bin/zsh
# G9: NEON ggml_vec_dot_bf16 (GGML_BF16_NEON=1 via --bf16-neon).
# 1) compute floor A/B, cold: 75 s pause before each run, observe --pin --fixed, 1 prompt x 100 tokens;
# 2) step logits on the same inputs: base run, then base and neon forced to the base run's ids.
# ./heavy.sh zsh results/g9-20261107-003559/run.sh
set -u
D=results/g9-20261107-003559; S=/private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-B7-floor-profile/2f2c1267-de6a-4e13-994a-6ea7ea44964b/scratchpad/g9; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
{ background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
for i in 1 2 3; do for v in base neon; do
  extra=(); [[ $v == neon ]] && extra=(--bf16-neon)
  n=floor-$i-$v; sleep 75
  build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch "${extra[@]}" -n 100 --prompts 1-1 -o $D/$n.tsv > $D/$n.json 2> $D/$n.stderr
  awk -F'\t' '$2 == 1 {print $5 * 1000}' $D/$n.tsv | sort -n | awk -v n=$n '{a[NR] = $1} END {printf "%s median %.1f p10 %.1f p90 %.1f\n", n, a[int(NR/2)+1], a[int(NR*0.1)+1], a[int(NR*0.9)+1]}' | tee -a $D/floor.txt
done; done
B=(build/stream_bench -m $M -p data/trace_prompts.txt --mode hybrid --pin --no-expert-prefetch -n 48 --prompts 1-3)
"${B[@]}" -o $D/lg-base.tsv --step-logits $S/base.logits > $D/lg-base.json 2> $D/lg-base.stderr
"${B[@]}" -o $D/lg-base-forced.tsv --force $D/lg-base.tsv --step-logits $S/base-forced.logits > $D/lg-base-forced.json 2> $D/lg-base-forced.stderr
"${B[@]}" --bf16-neon -o $D/lg-neon-forced.tsv --force $D/lg-base.tsv --step-logits $S/neon-forced.logits > $D/lg-neon-forced.json 2> $D/lg-neon-forced.stderr
"${B[@]}" --bf16-neon -o $D/lg-neon-free.tsv > $D/lg-neon-free.json 2> $D/lg-neon-free.stderr
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
