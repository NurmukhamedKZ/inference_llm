#!/bin/zsh
# G20: floor decode (observe --pin --fixed --ecores 4: experts 0..7, no disk) for GGML_BF16_NEON variants, interleaved rounds.
# Usage: ./heavy.sh zsh g20_floor.sh results/g20-floor-<date> [rounds=3] [variants="0 1"] [n=96]
set -u
D=$1; R=${2:-3}; V=${=3:-0 1}; N=${4:-96}
M=models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf
mkdir -p $D; source ./bench_bg.sh; caffeinate -i -w $$ &
{ echo "date: $(date '+%F %T %z')"; echo "variants GGML_BF16_NEON: $V rounds $R n $N"; echo "swap: $(sysctl -n vm.swapusage)"
  echo "binary: build/stream_bench (fork $(git -C llama.cpp rev-parse --short HEAD), $(git -C llama.cpp status --porcelain | wc -l | tr -d ' ') local changes)"
  background before; } > $D/meta.txt
for r in $(seq $R); do for v in ${=V}; do
  vm_stat > $D/n$v.r$r.vm_before
  GGML_BF16_NEON=$v build/stream_bench -m $M -p data/trace_prompts.txt --prompts 1-3 --warmup 1 -n $N --mode observe --pin --fixed --ecores 4 ${=EXTRA:-} > $D/n$v.r$r.json 2> $D/n$v.r$r.stderr
  echo $? > $D/n$v.r$r.exit; vm_stat > $D/n$v.r$r.vm_after
  echo "n$v r$r: $(tail -1 $D/n$v.r$r.json | head -c 400)"; sleep 20
done; done
background after >> $D/meta.txt 2>/dev/null
