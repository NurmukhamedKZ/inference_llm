#!/bin/zsh
# llama-server (fork) over HTTP, mode by mode: prefill and generation from the server's own `timings` (G18).
# Usage: [PROMPTS=data/trace_prompts.txt] ./bench_server.sh <first shard .gguf> [n_gen=48] [prompts=1-3] -- "<mode>" "<mode>" ...
#   mode: words; KEY=VALUE words are the server's environment, the rest its extra flags, e.g.
#   ./bench_server.sh $M 48 1-3 -- "LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 512" \
#                                  "LLAMA_EXPERT_STREAM=8 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 2048"
# Each mode is its own server: start, one warmup prompt (the file's last, 16 tokens, not measured), then the measured
# prompts through /completion (stream_bench's chat template, temperature 0, no prompt cache), stop.
# Saves in results/server-bench-<date>/: meta.txt (background before/after, bench_bg.sh), per mode
# <i>.{cmd,env,jsonl,stderr,exit,monitor.tsv,vm_before,vm_after}, summary.md (python3 server_bench.py summary <dir>).
set -u
[[ -n ${HEAVY_LOCK_HELD:-} ]] || exec ${0:A:h}/heavy.sh zsh $0 "$@"  # the server is a heavy run (heavy.sh)
cd ${0:A:h}
MODEL=$1; NGEN=${2:-48}; RANGE=${3:-1-3}; shift 3; [[ ${1:-} == -- ]] && shift
PROMPTS=${PROMPTS:-data/trace_prompts.txt}
PORT=${PORT:-8091}
BIN=llama.cpp/build/bin/llama-server
DIR=results/server-bench-$(date +%Y%m%d-%H%M%S)
mkdir -p $DIR
caffeinate -i -w $$ &
source ./bench_bg.sh

{
  echo "date: $(date '+%F %T %z')"
  echo "command: $0 $MODEL $NGEN $RANGE -- $*"
  echo "lock: waited ${HEAVY_LOCK_WAITED:-?} s${HEAVY_LOCK_BUSY:+, held by: $HEAVY_LOCK_BUSY}"
  echo "host: $(sysctl -n hw.model), $(sysctl -n machdep.cpu.brand_string), $(( $(sysctl -n hw.memsize) / 1073741824 )) GB"
  echo "binary: $BIN (llama.cpp fork $(git -C llama.cpp rev-parse --short HEAD) $(git -C llama.cpp status --porcelain | wc -l | tr -d ' ') local changes)"
  echo "power: $(pmset -g batt | head -1 | sed "s/Now drawing from //")"
  echo "swap: $(sysctl -n vm.swapusage)"
  echo "memory: $(memory_pressure | tail -1)"
  echo "prompts: $PROMPTS $RANGE, $NGEN generated tokens each, 1 warmup prompt per mode"
  background before
} > $DIR/meta.txt

monitor() {  # as bench_stream.sh, rss of llama-server
  while :; do
    local mbs=$(iostat -d -c 2 -w 1 disk0 | tail -1 | awk '{print $3}')
    local swap=$(sysctl -n vm.swapusage | awk '{sub("M", "", $6); print $6}')
    local free=$(memory_pressure | awk '/free percentage/ {sub("%", "", $NF); print $NF}')
    local wired=$(vm_stat | awk '/wired down/ {sub("\\.", "", $NF); printf "%.2f", $NF * 16384 / 1e9}')
    local gpu=$(ioreg -r -d 1 -w 0 -c IOAccelerator | grep -o '"Device Utilization %"=[0-9]*' | head -1 | cut -d= -f2)
    local rss=$(ps -o rss= -p $(pgrep -nx llama-server || echo 0) 2>/dev/null | awk '{printf "%.2f", $1 / 1e6}')
    print "$(date +%s)\t$mbs\t$swap\t$free\t$wired\t${gpu:-nan}\t${rss:-nan}"
  done
}

srv= mon=
trap 'kill $srv $mon 2>/dev/null' EXIT INT TERM  # Ctrl-C: no orphan server holding heavy.lock, no monitor
i=0
for spec in "$@"; do
  i=$((i + 1))
  envs=() flags=()
  for w in ${=spec}; do [[ $w == [A-Z_]*=* ]] && envs+=($w) || flags+=($w); done
  cmd=($BIN -m $MODEL -lm mmap --no-repack -ngl 0 -t 4 -c 32768 -np 1 -b 4096 --jinja --reasoning-budget 0
       --host 127.0.0.1 --port $PORT $flags)
  print -r -- "$spec" > $DIR/$i.spec
  print -r -- "${envs[*]} ${cmd[*]}" > $DIR/$i.cmd
  print "unix\tdisk_MBps\tswap_used_MB\tmem_free_pct\twired_GB\tgpu_util_pct\trss_GB" > $DIR/$i.monitor.tsv
  vm_stat > $DIR/$i.vm_before
  monitor >> $DIR/$i.monitor.tsv &
  mon=$!
  env $envs "${cmd[@]}" > $DIR/$i.stderr 2>&1 &
  srv=$!
  python3 server_bench.py run --port $PORT --prompts $PROMPTS --range $RANGE -n $NGEN --pid $srv > $DIR/$i.jsonl 2>> $DIR/$i.stderr
  echo $? > $DIR/$i.exit
  kill $srv 2>/dev/null; wait $srv 2>/dev/null
  vm_stat > $DIR/$i.vm_after
  kill $mon 2>/dev/null
  srv= mon=
  echo "$i: exit $(cat $DIR/$i.exit) $spec"
done
background after >> $DIR/meta.txt
python3 server_bench.py summary $DIR | tee $DIR/summary.md
