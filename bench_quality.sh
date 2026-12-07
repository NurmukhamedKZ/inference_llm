#!/bin/zsh
# Quality check against the llama.cpp reference (IMPROVEMENTS.md, B4).
# Usage: ./bench_quality.sh <first shard .gguf> [extra llama-perplexity flags...]
#
# First run (no $QUALITY_BASE/logits.kld yet, default results/quality-base): saves the reference - perplexity of
# data/quality.txt and the full logits of every scored token (--kl-divergence-base, ~1 GB).
# Every later run: the same text through the given flags, compared with the reference:
# perplexity, KL divergence and top-1 agreement ("Same top p") per token.
# Everything lands in results/quality-<date>/: meta.txt, cmd, full log, exit code.
set -u
[[ -n ${HEAVY_LOCK_HELD:-} ]] || exec ${0:A:h}/heavy.sh zsh $0 "$@"  # one heavy run at a time (heavy.sh)
BIN=${LLAMA_BIN_DIR:-$(dirname $(command -v llama-cli))}  # LLAMA_BIN_DIR=llama.cpp/build/bin for our fork
MODEL=$1; shift
BASE_DIR=${QUALITY_BASE:-results/quality-base}  # one reference per model: QUALITY_BASE=results/quality-base-<model>
BASE=$BASE_DIR/logits.kld
CHUNKS=8  # 8 x 512 tokens of data/quality.txt: Russian and English Wikipedia (data/quality.sources)
if [[ -f $BASE ]]; then MODE=compare; DIR=results/quality-$(date +%Y%m%d-%H%M%S); KLD=(--kl-divergence --kl-divergence-base $BASE)
else MODE=base; DIR=$BASE_DIR; KLD=(--kl-divergence-base $BASE); fi
mkdir -p $DIR
caffeinate -i -w $$ &

{
  echo "date: $(date '+%F %T %z')"
  echo "mode: $MODE"
  echo "lock: waited ${HEAVY_LOCK_WAITED:-?} s${HEAVY_LOCK_BUSY:+, held by: $HEAVY_LOCK_BUSY}"
  echo "binary: $(command -v $BIN/llama-perplexity || echo $BIN/llama-perplexity)"
  echo "llama.cpp: $($BIN/llama-perplexity --version 2>&1 | grep -m1 version)"
  echo "power: $(pmset -g batt | head -1 | sed "s/Now drawing from //")"
  echo "swap: $(sysctl -n vm.swapusage)"
  echo "env: $(env | grep -E '^(GGML|LLAMA)_' | tr '\n' ' ')"
  echo "text: data/quality.txt, $CHUNKS chunks x 512 tokens"
  cat data/quality.sources
} > $DIR/meta.txt

# Reference flags: experts on the CPU via mmap, the rest on Metal, no repack (see CLAUDE.md)
cmd=($BIN/llama-perplexity -m $MODEL -f data/quality.txt -c 512 --chunks $CHUNKS -t 4
     -lm mmap --no-repack -ngl 99 --cpu-moe $KLD "$@")
print -r -- "${cmd[*]}" > $DIR/cmd
"${cmd[@]}" > $DIR/log 2>&1
echo $? > $DIR/exit
echo "swap after: $(sysctl -n vm.swapusage)" >> $DIR/meta.txt

echo "$MODE, exit $(cat $DIR/exit), $DIR"
grep -E "Final estimate|Mean PPL|Mean KLD|Same top p|RMS Δp|error" $DIR/log | tail -12
