#!/bin/zsh
# D1: compute floor (--fixed: experts 0..9 everywhere, nothing read after the first token) of one token
# vs the MTP check batch of 1 + N tokens; modes alternate, 75 s pause before each (B7 thermal)
set -u
D=$1; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf; H=mtp-head.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
{ background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
B=(build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch --greedy -n 100 --prompts 1-1)
for i in 1 2 3; do for v in base n1 n2; do
  extra=(); [[ $v == n1 ]] && extra=(--mtp $H --draft 1); [[ $v == n2 ]] && extra=(--mtp $H --draft 2)
  n=floor-$i-$v; sleep 75
  "${B[@]}" "${extra[@]}" -o $D/$n.tsv > $D/$n.json 2> $D/$n.stderr
done; done
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
