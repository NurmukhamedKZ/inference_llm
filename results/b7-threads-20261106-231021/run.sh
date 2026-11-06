#!/bin/zsh
# B7: sustained floor vs compute threads (thermal). Each run: 90 s idle to cool down, then
# observe --pin --fixed, 1 prompt x 300 tokens; per-token times in .tsv. ./heavy.sh zsh $D/run.sh $D
set -u
D=$1; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
{ background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
for i in 1 2; do for t in 4 3; do
  sleep 90
  n=$i-t$t
  build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch --cthreads $t -n 300 --prompts 1-1 -o $D/$n.tsv > $D/$n.json 2> $D/$n.stderr
  awk -F'\t' '$2 == 1 {s += $5 * 1000; c++; if (c % 30 == 0) {printf "%.0f ", s / 30; s = 0}} END {print ""}' $D/$n.tsv | sed "s/^/$n per 30 tokens: /" | tee -a $D/series.txt
done; done
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
