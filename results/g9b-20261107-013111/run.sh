#!/bin/zsh
# G9 mode 2 (f32 blocks of 16 + double) logits vs base; floor A/B base / neon1 / neon2 / tpool 50.
# ./heavy.sh zsh results/g9b-20261107-013111/run.sh
set -u
D=results/g9b-20261107-013111; S=/private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-B7-floor-profile/2f2c1267-de6a-4e13-994a-6ea7ea44964b/scratchpad/g9; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
{ background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
B=(build/stream_bench -m $M -p data/trace_prompts.txt --mode hybrid --pin --no-expert-prefetch -n 48 --prompts 1-3)
GGML_BF16_NEON=2 "${B[@]}" -o $D/lg-neon2-forced.tsv --force results/g9-20261107-003559/lg-base.tsv --step-logits $S/neon2-forced.logits > $D/lg-neon2-forced.json 2> $D/lg-neon2-forced.stderr
GGML_BF16_NEON=2 "${B[@]}" -o $D/lg-neon2-free.tsv > $D/lg-neon2-free.json 2> $D/lg-neon2-free.stderr
"${B[@]}" --tpool 50 -o $D/lg-tpool.tsv > $D/lg-tpool.json 2> $D/lg-tpool.stderr
for i in 1 2 3; do for v in base neon1 neon2 tpool; do
  env=(); extra=()
  case $v in neon1) env=(GGML_BF16_NEON=1);; neon2) env=(GGML_BF16_NEON=2);; tpool) extra=(--tpool 50);; esac
  n=floor-$i-$v; sleep 75
  env "${env[@]}" build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch "${extra[@]}" -n 100 --prompts 1-1 -o $D/$n.tsv > $D/$n.json 2> $D/$n.stderr
  awk -F'\t' '$2 == 1 {print $5 * 1000}' $D/$n.tsv | sort -n | awk -v n=$n '{a[NR] = $1} END {printf "%s median %.1f p10 %.1f p90 %.1f\n", n, a[int(NR/2)+1], a[int(NR*0.1)+1], a[int(NR*0.9)+1]}' | tee -a $D/floor.txt
done; done
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
