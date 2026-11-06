#!/bin/zsh
# B7: clean re-take of the floor profile: 90 s cool-down, observe --pin --fixed, 1 prompt x 300
# tokens, sample(1) for 25 s once 20 tokens are out. ./heavy.sh zsh $D/run.sh $D
set -u
D=$1; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
sleep 90
{ background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
cmd=(build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch -n 300 --prompts 1-1 -o $D/floor.tsv)
print -r -- "${cmd[*]}" > $D/floor.cmd
"${cmd[@]}" > $D/floor.json 2> $D/floor.stderr &
pid=$!
until [[ $(awk -F'\t' '$2 == 1' $D/floor.tsv 2>/dev/null | wc -l) -ge 20 ]] || ! kill -0 $pid 2>/dev/null; do sleep 0.5; done
echo "sample $pid 25 1 at $(date +%T)" >> $D/floor.cmd
sample $pid 25 1 -mayDie -file $D/floor.sample > /dev/null 2>&1
wait $pid; echo $? > $D/floor.exit
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
