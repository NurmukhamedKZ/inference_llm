#!/bin/zsh
# G11: element split of single-row binary ops (GGML_SPLIT_ROW=1) on top of --rs-view --tpool 50: tokens
# vs base, floor A/B (cold, 75 s pauses). Then the G9 mode 2 perplexity (--ubatch 8 --chunks 8).
# ./heavy.sh zsh results/g11-20261107-015909/run.sh
set -u
D=results/g11-20261107-015909; M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
source ./bench_bg.sh; caffeinate -i -w $$ &
{ background before; echo "swap before: $(sysctl -n vm.swapusage)"; } > $D/meta.txt
B=(build/stream_bench -m $M -p data/trace_prompts.txt --mode hybrid --pin --no-expert-prefetch -n 48 --prompts 1-3)
GGML_SPLIT_ROW=1 "${B[@]}" --rs-view --tpool 50 -o $D/lg-split.tsv > $D/lg-split.json 2> $D/lg-split.stderr
for i in 1 2 3; do for v in base split; do
  env=(); [[ $v == split ]] && env=(GGML_SPLIT_ROW=1)
  n=floor-$i-$v; sleep 75
  env "${env[@]}" build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch --rs-view --tpool 50 -n 100 --prompts 1-1 -o $D/$n.tsv > $D/$n.json 2> $D/$n.stderr
  awk -F'\t' '$2 == 1 {print $5 * 1000}' $D/$n.tsv | sort -n | awk -v n=$n '{a[NR] = $1} END {printf "%s median %.1f p10 %.1f p90 %.1f\n", n, a[int(NR/2)+1], a[int(NR*0.1)+1], a[int(NR*0.9)+1]}' | tee -a $D/floor.txt
done; done
GGML_BF16_NEON=2 build/stream_bench -m $M --mode hybrid --pin --no-expert-prefetch --ubatch 8 --ppl data/quality.txt --chunks 8 > $D/ppl8-ub8-neon2.json 2> $D/ppl8-ub8-neon2.stderr
{ background after; echo "swap after: $(sysctl -n vm.swapusage)"; } >> $D/meta.txt
