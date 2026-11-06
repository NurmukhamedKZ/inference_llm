#!/bin/zsh
# G7 replay: the trace's generated tokens (40 per prompt, 8 prompts) through the own slot cache,
# pread + F_NOCACHE in 8 threads, window 2.5 ms per layer. Each run under guard.sh (swap).
# ./heavy.sh zsh $D/run.sh $D
set -u
D=$1; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
{ background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
for c in 0 814 1628; do for p in 0 10; do
  n=c$c-p$p
  GUARD_MB=256 $D/guard.sh $D/$n build/proto_moe -m $M --mode replay --threads 8 --cache $c --predict $p --window 2.5 --per-prompt 40 -o $D/$n.tsv
  cat $D/$n.json; cat $D/$n.guard
done; done
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
