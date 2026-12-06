#!/bin/zsh
# B10: decode profile of Qwen4-35B-A3B Q4_K_M with stream_bench (as B5 + B7 on Flash-Next), one heavy.sh hold.
# Usage: ./heavy.sh zsh profile_decode.sh results/b10-decode-<date>      (a pause between stages cools the machine, B7)
#   1 best      the best Flash-Next mode: hybrid --pin ... (disk + compute), 3 prompts x N tokens: ms/token, faults, GB read
#   2 floor-cpu observe --pin --fixed (experts 0..7 of every layer, nothing read from disk): the compute floor on 4 CPU threads
#   3 floor-ec  the same with --ecores 4 (G16 E-core helpers)
#   4 floor-gpu the same with the core on Metal, experts on CPU (--gpu)
#   5 ops       floor-cpu with --op-times: ms per token by op / tensor / type (profile_groups.py groups it)
#   6 sample    sample(1) of the floor process: where the threads spend time (self-waiting at barriers included)
set -u
D=$1; N=${N:-96}; PAUSE=${PAUSE:-60}
M=models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf
P="-p data/trace_prompts.txt --prompts 1-3 --warmup 1"
mkdir -p $D
source ./bench_bg.sh
caffeinate -i -w $$ &
{ echo "date: $(date '+%F %T %z')"; echo "lock: waited ${HEAVY_LOCK_WAITED:-?} s${HEAVY_LOCK_BUSY:+, held by: $HEAVY_LOCK_BUSY}"
  echo "binary: build/stream_bench (fork $(git -C llama.cpp rev-parse --short HEAD), $(git -C llama.cpp status --porcelain | wc -l | tr -d ' ') local changes)"
  echo "power: $(pmset -g batt | head -1)"; echo "swap: $(sysctl -n vm.swapusage)"; echo "thermal: $(pmset -g therm | tr '\n' ' ')"
  background before; } > $D/meta.txt

run() {  # run <name> <stream_bench args...>: json, tsv, stderr, vm_stat before/after, 1 s monitor
  local name=$1; shift
  local cmd=(build/stream_bench -m $M ${=P} -n $N "$@" -o $D/$name.tsv)
  print -r -- "${cmd[*]}" > $D/$name.cmd
  vm_stat > $D/$name.vm_before
  (while :; do print "$(date +%s)\t$(iostat -d -c 2 -w 1 disk0 | tail -1 | awk '{print $3}')\t$(ioreg -r -d 1 -w 0 -c IOAccelerator | grep -o '"Device Utilization %"=[0-9]*' | head -1 | cut -d= -f2)\t$(sysctl -n vm.swapusage | awk '{sub("M", "", $6); print $6}')"; done) > $D/$name.monitor.tsv &
  local mon=$!
  "${cmd[@]}" > $D/$name.json 2> $D/$name.stderr; echo $? > $D/$name.exit
  kill $mon 2>/dev/null; vm_stat > $D/$name.vm_after
  echo "$name: exit $(cat $D/$name.exit) $(grep -o '"tg_tps":[0-9.]*' $D/$name.json | head -1)"
  sleep $PAUSE
}

run best      --mode hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512
run floor-cpu --mode observe --pin --fixed --no-expert-prefetch
run floor-ec  --mode observe --pin --fixed --no-expert-prefetch --ecores 4
run floor-gpu --mode observe --pin --fixed --no-expert-prefetch --gpu
run ops       --mode observe --pin --fixed --no-expert-prefetch --op-times $D/ops.tsv

# 6) sample of the floor: 300 tokens of prompt 1, sample 25 s once generation is under way
cmd=(build/stream_bench -m $M -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch -n 300 --prompts 1-1 -o $D/sample-run.tsv)
print -r -- "${cmd[*]}" > $D/sample.cmd
"${cmd[@]}" > $D/sample.json 2> $D/sample.stderr &
pid=$!
until [[ $(awk -F'\t' '$2 == 1' $D/sample-run.tsv 2>/dev/null | wc -l) -ge 20 ]] || ! kill -0 $pid 2>/dev/null; do sleep 1; done
sample $pid 25 1 -mayDie -file $D/floor.sample > /dev/null 2>&1; gzip -f $D/floor.sample
wait $pid; echo $? > $D/sample.exit
{ background after; echo "thermal after: $(pmset -g therm | tr '\n' ' ')"; } >> $D/meta.txt
