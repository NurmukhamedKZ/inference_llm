#!/bin/zsh
# Run a command; kill it if swapouts grow by more than GUARD_MB (default 256). Usage: guard.sh <out-prefix> <cmd...>
out=$1; shift
so() { vm_stat | awk '/Swapouts/ {print $2}' }
s0=$(so); "$@" > $out.json 2> $out.stderr & pid=$!
peak=0
while kill -0 $pid 2>/dev/null; do
  d=$(( ($(so) - s0) * 16384 / 1048576 ))
  r=$(ps -o rss= -p $pid 2>/dev/null | tr -d ' '); (( ${r:-0} > peak )) && peak=${r:-0}
  if (( d > ${GUARD_MB:-256} )); then kill $pid; echo "guard: killed, swapouts +$d MB" >> $out.guard; fi
  sleep 1
done
wait $pid; echo "exit $? swapouts +$(( ($(so) - s0) * 16384 / 1048576 )) MB, peak RSS $(( peak / 1024 )) MB, wired $(vm_stat | awk '/wired down/ {printf "%.2f", $NF*16384/1e9}') GB after" >> $out.guard
