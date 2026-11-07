#!/bin/zsh
set -u
M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
B="hybrid --pin --no-expert-prefetch"
D=results/a14-check-$(date +%Y%m%d-%H%M%S); mkdir -p $D; cp $0 $D/engine.sh
build/stream_bench -m $M --mode ${=B} --touch-threads 2 --skip-resident 8 --ppl data/quality.txt --chunks 1 > $D/ppl.json 2> $D/ppl.stderr
for k in 4 8 16; do
  build/stream_bench -m $M -p data/trace_prompts.txt --mode ${=B} --skip-resident $k --skip-check -n 32 --prompts 1-2 --warmup 1 -o $D/skip$k.tsv > $D/skip$k.json 2> $D/skip$k.stderr
done
./bench_stream.sh $M 32 1-2 -- "$B" "$B --skip-resident 4" "$B --skip-resident 8" "$B --skip-resident 16" "$B --touch-threads 2" "$B --touch-threads 4" "observe --pin --no-expert-prefetch --touch-threads 4" "$B"
echo $D
