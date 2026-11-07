#!/bin/zsh
# G16 floor: observe --pin --fixed, 300 tokens per run (past the ~18 s thermal step of B7), PAUSE s idle
# before each run, variant order rotated each round. ./heavy.sh zsh results/g16-floor-20261107-104237/run.sh
set -u
D=results/g16-floor-20261107-104237; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf; REPS=${REPS:-3}; PAUSE=${PAUSE:-75}
source ./bench_bg.sh; caffeinate -i -w $$ &
{ echo "lock: waited ${HEAVY_LOCK_WAITED:-?} s"; echo "fork: $(git -C llama.cpp rev-parse --short HEAD) + working tree"; background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
vm_stat > $D/vm_before
V=(base ec1 ec2 ec2-nommid ec4)
for r in $(seq $REPS); do
  for k in $(seq 0 $((${#V} - 1))); do
    v=${V[$(( (k + r - 1) % ${#V} + 1 ))]}
    extra=(); envs=()
    case $v in ec1) extra=(--ecores 1);; ec2) extra=(--ecores 2);; ec4) extra=(--ecores 4);; ec2-nommid) extra=(--ecores 2); envs=(GGML_ECORES_NO_MMID=1);; esac
    n=floor-$r-$v; sleep $PAUSE
    env $envs build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch --rs-view --tpool 50 $extra -n 300 --prompts 1-1 -o $D/$n.tsv > $D/$n.json 2> $D/$n.stderr
    echo "$n $(date +%T) exit $?" >> $D/runs.txt
  done
done
vm_stat > $D/vm_after
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
