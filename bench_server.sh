#!/bin/zsh
# llama-server (fork) over HTTP, mode by mode: the target metrics of the project (B10) from the server's `timings`:
#   generation tok/s (n_gen tokens x trace_prompts 1-3), prefill tok/s and time to first token (data/long_prompts.txt: 2k, 8k).
# Usage: [GEN=data/trace_prompts.txt] [PP=data/long_prompts.txt] [PP_N=8] [PP_RANGE=0-1] [ROUNDS=1] [GUARD_MB=4096] \
#        ./bench_server.sh <model .gguf> [n_gen=256] [prompts=1-3] -- "<mode>" "<mode>" ...
#   mode: words; KEY=VALUE words are the server's environment, the rest its extra flags (after the defaults, so they win), e.g.
#   ./bench_server.sh $M 256 1-3 -- "LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 512" \
#                                   "LLAMA_EXPERT_STREAM=4 LLAMA_EXPERT_AHEAD=1 LLAMA_PIN_CORE=1 LLAMA_NO_EXPERT_PREFETCH=1 GGML_ECORES=4 GGML_SCHED_OFFLOAD_ACCEL=1 -ub 4096"
#   BMOE=<bmoe-server> (B11): that mode runs BigMoeOnEdge's server instead - only -m, -c, --host, --port from here,
#   the mode's other words are its flags; e.g. "BMOE=research/repos/bigmoeonedge/src/build/bin/bmoe-server --auto --data-dir <dir>"
#   PP= (empty): generation only. ROUNDS=N: the whole mode list N times (A B C A B C ...), a mode's rounds are one row.
# Each run is its own server: start, one warmup prompt (the gen file's last, 16 tokens, not measured), the gen prompts,
# then the long prompts (PP_N tokens each) through /completion (stream_bench's chat template, temperature 0, no prompt
# cache, streamed: client-side TTFT), stop. GUARD_MB: swapouts above it during a run kill the server (B7 lesson).
# Saves in results/server-bench-<date>/: meta.txt (background and thermal state before/after, bench_bg.sh), per run
# <i>.{spec,cmd,jsonl,stderr,exit,buffers,monitor.tsv,vm_before,vm_after}, summary.md (python3 server_bench.py summary <dir>).
# <i>.buffers: buffer sizes and overridden tensors from the load log - filled only when the mode has -v (debug level). A hidden
#   weight copy (CLAUDE.md "Скрытые копии весов") is a model buffer not named *_Mapped. Plain -ngl 99 swaps ~2 GB at start on a
#   loaded machine (Metal buffers wire memory, other apps go to swap); GUARD_MB stops real copies.
set -u
[[ -n ${HEAVY_LOCK_HELD:-} ]] || exec ${0:A:h}/heavy.sh zsh $0 "$@"  # the server is a heavy run (heavy.sh)
cd ${0:A:h}
MODEL=$1; NGEN=${2:-256}; RANGE=${3:-1-3}; shift 3; [[ ${1:-} == -- ]] && shift
GEN=${GEN:-data/trace_prompts.txt}; PP=${PP-data/long_prompts.txt}; PP_N=${PP_N:-8}; ROUNDS=${ROUNDS:-1}; GUARD_MB=${GUARD_MB:-4096}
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
  echo "prompts: gen $GEN $RANGE x $NGEN tokens; prefill ${PP:-none} ($PP_N tokens each); 1 warmup prompt per run; $ROUNDS round(s); guard ${GUARD_MB} MB swapouts"
  echo "thermal: $(pmset -g therm | tr '\n' ' ')"
  background before
} > $DIR/meta.txt

swapouts_mb() { vm_stat | awk '/^Swapouts/ {sub("\\.", "", $NF); printf "%d", $NF * 16384 / 1e6}'; }
monitor() {  # as bench_stream.sh, rss of llama-server; $1 = run id, $2 = server pid: kills it when swapouts pass GUARD_MB
  local so0=$(swapouts_mb)
  while :; do
    (( $(swapouts_mb) - so0 > GUARD_MB )) && { echo "swapouts +$(( $(swapouts_mb) - so0 )) MB > $GUARD_MB" > $DIR/$1.stopped; kill $2 2>/dev/null; return; }
    local mbs=$(iostat -d -c 2 -w 1 disk0 | tail -1 | awk '{print $3}')
    local swap=$(sysctl -n vm.swapusage | awk '{sub("M", "", $6); print $6}')
    local free=$(memory_pressure | awk '/free percentage/ {sub("%", "", $NF); print $NF}')
    local wired=$(vm_stat | awk '/wired down/ {sub("\\.", "", $NF); printf "%.2f", $NF * 16384 / 1e9}')
    local gpu=$(ioreg -r -d 1 -w 0 -c IOAccelerator | grep -o '"Device Utilization %"=[0-9]*' | head -1 | cut -d= -f2)
    local rss=$(ps -o rss= -p $2 2>/dev/null | awk '{printf "%.2f", $1 / 1e6}')
    print "$(date +%s)\t$mbs\t$swap\t$free\t$wired\t${gpu:-nan}\t${rss:-nan}"
  done
}

srv= mon=
trap 'kill $srv $mon 2>/dev/null' EXIT INT TERM  # Ctrl-C: no orphan server holding heavy.lock, no monitor
ppargs=(); [[ -n $PP ]] && ppargs=(--pp $PP --pp-n $PP_N); [[ -n $PP && -n ${PP_RANGE:-} ]] && ppargs+=(--pp-range $PP_RANGE)
i=0
for round in {1..$ROUNDS}; do
for spec in "$@"; do
  i=$((i + 1))
  envs=() flags=() bmoe=
  for w in ${=spec}; do
    if [[ $w == BMOE=* ]]; then bmoe=${w#BMOE=}; elif [[ $w == [A-Z_]*=* ]]; then envs+=($w); else flags+=($w); fi
  done
  cmd=($BIN -m $MODEL -lm mmap --no-repack -ngl 0 -t 4 -c 32768 -np 1 -b 4096 --jinja --reasoning-budget 0
       --host 127.0.0.1 --port $PORT $flags)  # -c always (M1: the default is 304k and swaps)
  [[ -n $bmoe ]] && cmd=($bmoe -m $MODEL -c 32768 --host 127.0.0.1 --port $PORT $flags)
  print -r -- "$spec" > $DIR/$i.spec
  print -r -- "${envs[*]} ${cmd[*]}" > $DIR/$i.cmd
  print "unix\tdisk_MBps\tswap_used_MB\tmem_free_pct\twired_GB\tgpu_util_pct\trss_GB" > $DIR/$i.monitor.tsv
  vm_stat > $DIR/$i.vm_before
  env $envs "${cmd[@]}" > $DIR/$i.stderr 2>&1 &
  srv=$!
  monitor $i $srv >> $DIR/$i.monitor.tsv &
  mon=$!
  python3 server_bench.py run --port $PORT --gen $GEN --range $RANGE -n $NGEN ${ppargs[@]} --pid $srv > $DIR/$i.jsonl 2>> $DIR/$i.stderr
  echo $? > $DIR/$i.exit
  kill $srv 2>/dev/null; wait $srv 2>/dev/null
  vm_stat > $DIR/$i.vm_after
  kill $mon 2>/dev/null
  srv= mon=
  awk '/model buffer size/ {s[$4] += $(NF-1)} /overridden to/ {o[$NF]++} /(KV|RS) buffer size/ {c[$4 " " $5] += $(NF-1)} /sched_reserve:.*compute buffer size/ {c[$4 " " $5] = $(NF-1)}
       END {for (k in s) print "model buffer", k, int(s[k]), "MiB"; for (k in o) print "tensors overridden to", k, o[k]
            for (k in c) print k, "buffer", int(c[k]), "MiB"}' $DIR/$i.stderr | sort > $DIR/$i.buffers
  echo "$i (round $round): exit $(cat $DIR/$i.exit)$([[ -f $DIR/$i.stopped ]] && echo " STOPPED: $(cat $DIR/$i.stopped)") $spec"
done
done
{ background after; echo "thermal after: $(pmset -g therm | tr '\n' ' ')"; } >> $DIR/meta.txt
python3 server_bench.py summary $DIR | tee $DIR/summary.md
