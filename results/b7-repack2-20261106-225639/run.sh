#!/bin/zsh
# B7: --repack-core A/B on the compute floor, alternating, 1 prompt x 100 tokens, each run under guard.sh.
# ./heavy.sh zsh $D/run.sh $D
set -u
D=$1; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
{ background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
for i in 1 2 3; do for v in base repack; do
  extra=(); [[ $v == repack ]] && extra=(--repack-core)
  n=$i-$v
  $D/guard.sh $D/$n build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch "${extra[@]}" -n 100 --prompts 1-1 -o $D/$n.tsv
  awk -F'\t' '$2 == 1 {print $5 * 1000}' $D/$n.tsv | sort -n | awk -v n=$n '{a[NR] = $1} END {printf "%s median %.1f p10 %.1f p90 %.1f\n", n, a[int(NR/2)+1], a[int(NR*0.1)+1], a[int(NR*0.9)+1]}' | tee -a $D/medians.txt
done; done
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
