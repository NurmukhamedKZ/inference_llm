#!/bin/zsh
# G7 replay, sensitivity: tight-packed 4 GB (2140 experts), 6 GB arena (2440 slots), window 3.1 ms (hot floor).
set -u
D=$1; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
{ background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta2.txt
for spec in "2140 10 2.5" "2440 10 2.5" "1628 10 3.1"; do
  set -- ${=spec}; n=c$1-p$2-w$3
  GUARD_MB=256 $D/guard.sh $D/$n build/proto_moe -m $M --mode replay --threads 8 --cache $1 --predict $2 --window $3 --per-prompt 40 -o $D/$n.tsv
done
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta2.txt
