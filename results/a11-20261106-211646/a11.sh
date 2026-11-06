#!/bin/zsh
# A11: start-up of stream_bench with and without expert prefetch at load. Run from the worktree under heavy.sh.
set -u
M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
DIR=results/a11-$(date +%Y%m%d-%H%M%S); mkdir -p $DIR
{ echo "date: $(date '+%F %T %z')"; echo "lock: waited ${HEAVY_LOCK_WAITED:-?} s"; echo "swap: $(sysctl -n vm.swapusage)"; echo "binary: build/stream_bench, fork $(git -C llama.cpp rev-parse --short HEAD)"; } > $DIR/meta.txt
cp $0 $DIR/a11.sh
i=0
for args in "hybrid --pin" "hybrid --pin --no-expert-prefetch" "hybrid --pin" "hybrid --pin --no-expert-prefetch"; do
  i=$((i+1)); name=$i-${${args// /}//--/}
  ( while :; do print "$(date +%s.%N | cut -c1-14)\t$(iostat -d -c 2 -w 1 disk0 | tail -1 | awk '{print $3}')"; done ) > $DIR/$name.disk.tsv &
  mon=$!
  date +%s.%N | cut -c1-14 > $DIR/$name.t0
  build/stream_bench -m $M -p data/trace_prompts.txt -n 48 --prompts 1-1 --warmup 0 -o $DIR/$name.tsv --mode ${=args} > $DIR/$name.json 2> $DIR/$name.stderr
  echo $? > $DIR/$name.exit
  kill $mon; sleep 3
done
echo $DIR
