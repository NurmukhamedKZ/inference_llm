#!/bin/zsh
# Gate 1 (A13): vnode_bench configs alternating, REPS rounds. Run from the worktree root under heavy.sh.
set -u
REPS=${REPS:-3}
M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
DIR=results/vnode-$(date +%Y%m%d-%H%M%S); mkdir -p $DIR
cp $0 $DIR/gate.sh
caffeinate -i -w $$ &
source ./bench_bg.sh
{ echo "date: $(date '+%F %T %z')"; echo "lock: waited ${HEAVY_LOCK_WAITED:-?} s${HEAVY_LOCK_BUSY:+, held by: $HEAVY_LOCK_BUSY}"
  echo "power: $(pmset -g batt | head -1)"; background before; } > $DIR/meta.txt
vm_stat > $DIR/vm_before
CFGS=(
  "--b none"
  "--b hint --b-file 2"
  "--b hint --b-file 3"
  "--b hint --b-file 4"
  "--b touch --b-file 2"
  "--b touch --b-file 3"
  "--b touch --b-file 4"
  "--a-experts 0 --b touch --b-file 2"
  "--a-experts 0 --b touch --b-file 3"
  "--a-experts 0 --b touch --b-file 4"
)
for r in $(seq $REPS); do
  for at in ${=ATS:-1 4}; do
    for c in $CFGS; do
      out=$(build/vnode_bench -m $M --a-threads $at ${=c} 2>>$DIR/stderr)
      echo "{\"rep\":$r,\"cfg\":\"$c\",${out#\{}" >> $DIR/runs.jsonl
    done
  done
done
vm_stat > $DIR/vm_after
{ echo "swap: $(sysctl -n vm.swapusage)"; background after; } >> $DIR/meta.txt
echo $DIR
