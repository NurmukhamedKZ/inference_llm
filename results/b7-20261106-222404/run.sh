#!/bin/zsh
# B7: compute floor profile. 1) sample(1) of the whole process during --fixed generation;
# 2) --op-times per-node timers. Run under ./heavy.sh from the repo root: ./heavy.sh zsh $D/run.sh $D
set -u
D=$1; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh
{ echo "date: $(date '+%F %T %z')"; echo "lock: waited ${HEAVY_LOCK_WAITED:-?} s"; echo "power: $(pmset -g batt | head -1)"; background before; } > $D/meta.txt
caffeinate -i -w $$ &
# 1) floor + sample: 1 prompt, 300 tokens; sample 25 s once generation is under way
cmd=(build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch -n 300 --prompts 1-1 -o $D/floor.tsv)
print -r -- "${cmd[*]}" > $D/floor.cmd
"${cmd[@]}" > $D/floor.json 2> $D/floor.stderr &
pid=$!
until [[ $(awk -F'\t' '$2 == 1' $D/floor.tsv 2>/dev/null | wc -l) -ge 20 ]] || ! kill -0 $pid 2>/dev/null; do sleep 1; done
echo "sample $pid 25 at $(date +%T)" >> $D/floor.cmd
sample $pid 25 1 -mayDie -file $D/floor.sample > /dev/null 2>&1
wait $pid; echo $? > $D/floor.exit
# 2) per-node timers: 3 prompts x 64 tokens, 1 warmup
cmd=(build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch -n 64 --prompts 1-3 --warmup 1 --op-times $D/ops.tsv -o $D/ops-run.tsv)
print -r -- "${cmd[*]}" > $D/ops.cmd
"${cmd[@]}" > $D/ops.json 2> $D/ops.stderr; echo $? > $D/ops.exit
background after >> $D/meta.txt
