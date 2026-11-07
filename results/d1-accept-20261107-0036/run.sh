#!/bin/bash
# usage: run.sh <R> <prompt i> <n draft>
R=$1; i=$2; n=$3
M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
H=models/MTP/mtp-Qwen3.8-Flash-Next-shared-Q8_0.gguf
sysctl vm.swapusage > $R/p$i-n$n.swap
vm_stat | grep -E "Swapouts|Pageouts" >> $R/p$i-n$n.swap
llama.cpp/build/bin/llama-speculative-simple -m $M -md $H --spec-type draft-mtp --spec-draft-n-max $n --spec-draft-n-min 0 \
  -f $R/p$i.txt -n 48 -c 4096 --temp 0 --top-k 1 --seed 1 -lm mmap --no-repack -ngl 99 --n-cpu-moe 99 -ngld 99 -cmoed \
  > $R/p$i-n$n.out 2> $R/p$i-n$n.err
echo "exit $?" >> $R/p$i-n$n.err
sysctl vm.swapusage >> $R/p$i-n$n.swap
vm_stat | grep -E "Swapouts|Pageouts" >> $R/p$i-n$n.swap
