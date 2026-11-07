#!/bin/zsh
# G11: why the main thread does more of each matmul - thread QoS / priority. Floor A/B, cold (75 s pauses):
# A = --rs-view --tpool 50; B = A + --qos (USER_INTERACTIVE, inherited by the pool); C = A + --tprio 2 (SCHED_FIFO 40).
# ./heavy.sh zsh results/g11b-20261107-022806/run.sh
set -u
D=results/g11b-20261107-022806; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
{ background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
for i in 1 2 3; do for v in A B C; do
  extra=(); case $v in B) extra=(--qos);; C) extra=(--tprio 2);; esac
  n=floor-$i-$v; sleep 75
  build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch --rs-view --tpool 50 "${extra[@]}" -n 100 --prompts 1-1 -o $D/$n.tsv > $D/$n.json 2> $D/$n.stderr
  awk -F'\t' '$2 == 1 {print $5 * 1000}' $D/$n.tsv | sort -n | awk -v n=$n '{a[NR] = $1} END {printf "%s median %.1f p10 %.1f p90 %.1f\n", n, a[int(NR/2)+1], a[int(NR*0.1)+1], a[int(NR*0.9)+1]}' | tee -a $D/floor.txt
done; done
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
