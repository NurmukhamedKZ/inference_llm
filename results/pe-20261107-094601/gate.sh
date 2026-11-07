#!/bin/zsh
# Gate 3 (G16): pe_bench variants, REPS rounds, order rotated each round, PAUSE s idle before every run.
# Run from the worktree root under heavy.sh: ./heavy.sh zsh <this script>
set -u
REPS=${REPS:-3}; PAUSE=${PAUSE:-75}; SECS=${SECS:-60}
DIR=results/pe-$(date +%Y%m%d-%H%M%S); mkdir -p $DIR
cp $0 $DIR/gate.sh
caffeinate -i -w $$ &
source ./bench_bg.sh
{ echo "date: $(date '+%F %T %z')"; echo "lock: waited ${HEAVY_LOCK_WAITED:-?} s${HEAVY_LOCK_BUSY:+, held by: $HEAVY_LOCK_BUSY}"
  echo "binary: build/pe_bench ($(shasum build/pe_bench | cut -c1-12)), libggml-cpu from llama.cpp/build/bin ($(git -C llama.cpp rev-parse --short HEAD))"
  echo "power: $(pmset -g batt | head -1)"; echo "swap: $(sysctl -n vm.swapusage)"; background before; } > $DIR/meta.txt
vm_stat > $DIR/vm_before
CFGS=(
"--p 4"
"--p 4 --e 2"
"--p 4 --e 4"
"--p 4 --e 6"
"--p 4 --e 6 --eqos background"
"--p 10 --pqos default"
)
n=${#CFGS}
for r in $(seq $REPS); do
  for k in $(seq 0 $((n - 1))); do
    c=${CFGS[$(( (k + r - 1) % n + 1 ))]}
    sleep $PAUSE
    out=$(build/pe_bench --secs $SECS ${=c} 2>>$DIR/stderr)
    echo "{\"rep\":$r,\"cfg\":\"$c\",\"at\":\"$(date +%T)\",${out#\{}" >> $DIR/runs.jsonl
  done
done
vm_stat > $DIR/vm_after
{ echo "swap after: $(sysctl -n vm.swapusage)"; background after; } >> $DIR/meta.txt
echo $DIR
