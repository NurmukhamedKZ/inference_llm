#!/bin/zsh
# Generation on real prompts with the expert prefetcher (stream_bench.cpp), mode by mode.
# Usage: [PROMPTS=data/prefill_prompts.txt] ./bench_stream.sh <first shard .gguf> [n_gen=48] [prompts=1-3] -- "<mode args>" "<mode args>" ...
#   e.g. ./bench_stream.sh models/.../-00001-of-00004.gguf 48 1-3 -- "none" "pread --pin"
# Each mode is its own process: one warmup prompt (not measured, from the end of the prompt file)
# puts the page cache in a comparable state, then the measured prompts.
# Saves in results/stream-<date>/: meta.txt (with background load before/after, bench_bg.sh), per mode <i>-<name>.{cmd,json,tsv,logits,stderr,exit,monitor.tsv,vm_before,vm_after},
# summary.md (python3 stream_summary.py <dir>).
set -u
[[ -n ${HEAVY_LOCK_HELD:-} ]] || exec ${0:A:h}/heavy.sh zsh $0 "$@"  # one heavy run at a time (heavy.sh)
MODEL=$1; NGEN=${2:-48}; RANGE=${3:-1-3}; shift 3; [[ ${1:-} == -- ]] && shift
PROMPTS=${PROMPTS:-data/trace_prompts.txt}
DIR=results/stream-$(date +%Y%m%d-%H%M%S)
mkdir -p $DIR
caffeinate -i -w $$ &
source ${0:A:h}/bench_bg.sh

{
  echo "date: $(date '+%F %T %z')"
  echo "command: $0 $MODEL $NGEN $RANGE -- $*"
  echo "lock: waited ${HEAVY_LOCK_WAITED:-?} s${HEAVY_LOCK_BUSY:+, held by: $HEAVY_LOCK_BUSY}"
  echo "host: $(sysctl -n hw.model), $(sysctl -n machdep.cpu.brand_string), $(( $(sysctl -n hw.memsize) / 1073741824 )) GB"
  echo "binary: build/stream_bench (llama.cpp fork $(git -C llama.cpp rev-parse --short HEAD) $(git -C llama.cpp status --porcelain | wc -l | tr -d ' ') local changes)"
  echo "power: $(pmset -g batt | head -1 | sed "s/Now drawing from //")"
  echo "swap: $(sysctl -n vm.swapusage)"
  echo "memory: $(memory_pressure | tail -1)"
  echo "prompts: $PROMPTS $RANGE, $NGEN generated tokens each, 1 warmup prompt per mode"
  background before
} > $DIR/meta.txt

monitor() {
  while :; do
    local mbs=$(iostat -d -c 2 -w 1 disk0 | tail -1 | awk '{print $3}')
    local swap=$(sysctl -n vm.swapusage | awk '{sub("M", "", $6); print $6}')
    local free=$(memory_pressure | awk '/free percentage/ {sub("%", "", $NF); print $NF}')
    local wired=$(vm_stat | awk '/wired down/ {sub("\\.", "", $NF); printf "%.2f", $NF * 16384 / 1e9}')
    local gpu=$(ioreg -r -d 1 -w 0 -c IOAccelerator | grep -o '"Device Utilization %"=[0-9]*' | head -1 | cut -d= -f2)
    local rss=$(ps -o rss= -p $(pgrep -nx stream_bench || echo 0) 2>/dev/null | awk '{printf "%.2f", $1 / 1e6}')
    print "$(date +%s)\t$mbs\t$swap\t$free\t$wired\t${gpu:-nan}\t${rss:-nan}"
  done
}

i=0
for args in "$@"; do
  i=$((i + 1))
  name=$i-${${args// /}//--/}
  cmd=(build/stream_bench -m $MODEL -p $PROMPTS -n $NGEN --prompts $RANGE --warmup 1
       -o $DIR/$name.tsv --logits-out $DIR/$name.logits --mode ${=args})
  print -r -- "${cmd[*]}" > $DIR/$name.cmd
  print "unix\tdisk_MBps\tswap_used_MB\tmem_free_pct\twired_GB\tgpu_util_pct\trss_GB" > $DIR/$name.monitor.tsv
  vm_stat > $DIR/$name.vm_before
  monitor >> $DIR/$name.monitor.tsv &
  mon=$!
  "${cmd[@]}" > $DIR/$name.json 2> $DIR/$name.stderr
  echo $? > $DIR/$name.exit
  vm_stat > $DIR/$name.vm_after
  kill $mon 2>/dev/null
  echo "$name: exit $(cat $DIR/$name.exit) $(cat $DIR/$name.json)"
done
background after >> $DIR/meta.txt
python3 stream_summary.py $DIR | tee $DIR/summary.md
