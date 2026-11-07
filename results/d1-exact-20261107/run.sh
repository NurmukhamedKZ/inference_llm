#!/bin/bash
# D1: greedy baseline vs --mtp N=1,2,3 on prompts 1-3 x 48 tokens; tokens (.tsv) for the bit-exact check
R=$1; shift
M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
H=models/MTP/mtp-Qwen3.8-Flash-Next-shared-Q8_0.gguf
B="build/stream_bench -m $M -p data/trace_prompts.txt --mode hybrid --pin --no-expert-prefetch -n 48 --prompts 1-3"
for cfg in "$@"; do
  name=$(echo "$cfg" | sed -E 's#--mtp [^ ]+#mtp#' | tr ' ' '_' | tr -d '-')
  { sysctl vm.swapusage; vm_stat | grep -E "Swapouts|Pageouts"; } > $R/$name.swap
  /usr/bin/time -l $B $cfg -o $R/$name.tsv > $R/$name.json 2> $R/$name.err; echo "exit $?" >> $R/$name.err
  { sysctl vm.swapusage; vm_stat | grep -E "Swapouts|Pageouts"; } >> $R/$name.swap
done
