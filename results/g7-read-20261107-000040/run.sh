#!/bin/zsh
# G7 read microbenchmark: cold experts (mincore: not resident), pread + F_NOCACHE.
# ./heavy.sh zsh results/g7-read-20261107-000040/run.sh
set -u
D=results/g7-read-20261107-000040; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf; A3=/private/tmp/claude-501/-Users-nurma-vscode-projects-inference-llm--claude-worktrees-task-B7-floor-profile/2f2c1267-de6a-4e13-994a-6ea7ea44964b/scratchpad/a3-layer24.bin
source ./bench_bg.sh; caffeinate -i -w $$ &
{ background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
for r in 1 2; do
  for t in 4 8 16; do build/proto_moe -m $M --mode readtest --threads $t --n 400 2>>$D/stderr | tee -a $D/readtest.jsonl; done
  build/proto_moe -m $M --mode readtest --threads 8 --n 400 --exact 2>>$D/stderr | tee -a $D/readtest.jsonl
  build/proto_moe -m $M --mode readtest --threads 8 --n 300 --a3-layer 24 2>>$D/stderr | tee -a $D/readtest.jsonl
  build/proto_moe -m $M --mode readtest --threads 8 --n 300 --a3-layer 24 --a3 $A3 2>>$D/stderr | tee -a $D/readtest.jsonl
done
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
