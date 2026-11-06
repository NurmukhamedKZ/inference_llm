# Background load snapshot for measurement logs; sourced by bench_stream.sh and bench_llama.sh.
# background <label>: top-8 processes by CPU (second sample of `top -l 2`: the first one has no CPU
# deltas), GPU utilization, free memory and swap. If the CPU of foreign processes (all of the top 8
# but top itself and the model binaries) sums above BG_DIRTY_PCT (default 30, % of one core),
# prints a `dirty: <label>: ...` line; the summary scripts turn it into a warning.
# ponytail: sums only the top 8; the tail below them is ~1% each.
background() {
  local top=$(top -l 2 -o cpu -n 8 -stats pid,cpu,mem,command | awk '/^PID/ {n++} n == 2')
  echo "background $1: $(date '+%T')"
  echo "  gpu util: $(ioreg -r -d 1 -w 0 -c IOAccelerator | grep -o '"Device Utilization %"=[0-9]*' | head -1 | cut -d= -f2)%"
  echo "  memory: $(memory_pressure | tail -1)"
  echo "  swap: $(sysctl -n vm.swapusage)"
  print -r -- "$top" | sed 's/^/  /'
  print -r -- "$top" | awk -v lim=${BG_DIRTY_PCT:-30} -v label=$1 '
    NR > 1 && $4 !~ /^(top|stream_bench|llama-bench|llama-cli|llama-perplexity)$/ {
      sum += $2; cmd = $4; for (i = 5; i <= NF; i++) cmd = cmd " " $i; who = who sprintf(", %s %.0f", cmd, $2) }
    END { if (sum > lim) printf "dirty: %s: foreign CPU %.0f%% of a core > %d%% (%s)\n", label, sum, lim, substr(who, 3) }'
}
