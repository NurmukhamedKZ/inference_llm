#!/bin/zsh
# Baseline: llama.cpp streaming a model bigger than RAM via mmap.
# Usage: ./bench_llama.sh <first shard .gguf> [reps=3] [pp=128] [tg=32]
#
# Everything lands in results/llama-<date>/ so any run can be audited later:
#   meta.txt                 date, command, hardware, macOS, llama.cpp build, model files,
#                            power, swap and memory, background load before and after
#                            (bench_bg.sh: top CPU, GPU; `dirty:` lines)
#   <cfg>.cmd                exact llama-bench command
#   <cfg>.jsonl              llama-bench raw results, every repetition (samples_ts)
#   <cfg>.stderr             llama-bench full log (errors are here, never filtered)
#   <cfg>.exit               llama-bench exit code
#   <cfg>.monitor.tsv        every second: unix time, disk MB/s, swap used MB, free memory %
#   <cfg>.vm_before / after  vm_stat counters (pageins, swapins, swapouts)
#   summary.md               medians, SSD MB/s, swap traffic, warnings (bench_summary.py)
#
# Not run here: -ngl 99 without --n-cpu-moe (everything on the GPU). Metal needs every buffer a
# command buffer touches resident; a 74 GiB mmap is over recommendedMaxWorkingSetSize (12.7 GB)
# and fails with kIOGPUCommandBufferCallbackErrorOutOfMemory (results/gpu-debug.log, 2026-11-06).
set -u
[[ -n ${HEAVY_LOCK_HELD:-} ]] || exec ${0:A:h}/heavy.sh zsh $0 "$@"  # one heavy run at a time (heavy.sh)
BIN=${LLAMA_BIN_DIR:-$(dirname $(command -v llama-cli))}  # LLAMA_BIN_DIR=llama.cpp/build/bin for our fork
MODEL=$1; REPS=${2:-3}; PP=${3:-128}; TG=${4:-32}
DIR=results/llama-$(date +%Y%m%d-%H%M%S)
mkdir -p $DIR
caffeinate -i -w $$ &  # the Mac must not sleep mid-measurement
source ${0:A:h}/bench_bg.sh

{
  echo "date: $(date '+%F %T %z')"
  echo "command: $0 $*"
  echo "lock: waited ${HEAVY_LOCK_WAITED:-?} s${HEAVY_LOCK_BUSY:+, held by: $HEAVY_LOCK_BUSY}"
  echo "host: $(sysctl -n hw.model), $(sysctl -n machdep.cpu.brand_string), $(( $(sysctl -n hw.memsize) / 1073741824 )) GB"
  echo "macOS: $(sw_vers -productVersion) ($(sw_vers -buildVersion))"
  echo "binary: $(command -v $BIN/llama-bench || echo $BIN/llama-bench)"
  echo "llama.cpp: $($BIN/llama-bench --version 2>&1 | grep -m1 version)"
  echo "power: $(pmset -g batt | head -1 | sed "s/Now drawing from //")"
  echo "low power mode: $(pmset -g | awk '/lowpowermode/{print $2}')"
  echo "swap: $(sysctl -n vm.swapusage)"
  echo "memory: $(memory_pressure | tail -1)"
  echo "model files:"
  ls -l $(dirname $MODEL)/*.gguf
  background before
} > $DIR/meta.txt

monitor() {  # one line per second until killed
  while :; do
    local mbs=$(iostat -d -c 2 -w 1 disk0 | tail -1 | awk '{print $3}')
    local swap=$(sysctl -n vm.swapusage | awk '{sub("M", "", $6); print $6}')
    local free=$(memory_pressure | awk '/free percentage/ {sub("%", "", $NF); print $NF}')
    print "$(date +%s)\t$mbs\t$swap\t$free"
  done
}

run() {  # $1 = config name, rest = extra llama-bench flags
  local name=$1; shift
  # --repack 0: the default repack copies the CPU-side expert weights into anonymous memory,
  # which for a 74 GiB model goes straight to swap (12 GB swapped out on an 8-token test, slower)
  local cmd=($BIN/llama-bench -m $MODEL -t 4 -r $REPS -p $PP -n $TG -lm mmap --repack 0 -o jsonl "$@")
  print -r -- "${cmd[*]}" > $DIR/$name.cmd
  vm_stat > $DIR/$name.vm_before
  print "unix\tdisk_MBps\tswap_used_MB\tmem_free_pct" > $DIR/$name.monitor.tsv
  monitor >> $DIR/$name.monitor.tsv &
  local mon=$!
  echo "== $name: ${cmd[*]}"
  "${cmd[@]}" > $DIR/$name.jsonl 2> $DIR/$name.stderr
  echo $? > $DIR/$name.exit
  kill $mon 2>/dev/null
  vm_stat > $DIR/$name.vm_after
  echo "   exit $(cat $DIR/$name.exit)"
}

run cpu-moe -ngl 99 --n-cpu-moe 99  # experts on the CPU (page faults work there), the rest on Metal
run cpu -ngl 0                       # everything on the CPU

background after >> $DIR/meta.txt
python3 -I bench_summary.py $DIR | tee $DIR/summary.md
echo "saved to $DIR"
