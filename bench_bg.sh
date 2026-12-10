# Background load snapshot for measurement logs; sourced by bench_stream.sh and bench_llama.sh.
# background <label>: top-8 processes by CPU (second sample of `top -l 2`: the first one has no CPU
# deltas), GPU utilization, free memory and swap. Foreign CPU = the top 8 minus our own processes
# (top, the model binaries, the zsh/python of heavy.sh and the scripts, caffeinate) and minus
# kernel_task and WindowServer, which idle at ~15% each; those two get a line of their own (high
# kernel_task = thermal throttling or someone's I/O). If foreign CPU in the `before` sample sums
# above BG_DIRTY_PCT (default 30, % of one core), prints `dirty: before: ...`; the summary scripts
# turn it into a warning. The `after` sample is only recorded.
# ponytail: sums only the top 8; the tail below them is ~1% each.
background() {
  local -x LC_ALL=C  # BSD awk dies on non-ASCII process names and the sample comes out empty (B11)
  # iconv -c: top cuts long names mid-character, and the summary scripts read meta.txt as UTF-8
  local top=$(top -l 2 -o cpu -n 8 -stats pid,cpu,mem,command | iconv -c -f UTF-8 -t UTF-8 | awk '/^PID/ {n++} n == 2')
  echo "background $1: $(date '+%T')"
  echo "  gpu util: $(ioreg -r -d 1 -w 0 -c IOAccelerator | grep -o '"Device Utilization %"=[0-9]*' | head -1 | cut -d= -f2)%"
  echo "  memory: $(memory_pressure | tail -1)"
  echo "  swap: $(sysctl -n vm.swapusage)"
  print -r -- "$top" | sed 's/^/  /'
  print -r -- "$top" | awk -v lim=${BG_DIRTY_PCT:-30} -v label=$1 '
    NR == 1 || $4 ~ /^(top|stream_bench|llama-bench|llama-cli|llama-completion|llama-perplexity|zsh|python3?|Python|caffeinate)$/ { next }
    $4 == "kernel_task" || $4 == "WindowServer" { sys = sys sprintf(", %s %.0f", $4, $2); next }
    { sum += $2; cmd = $4; for (i = 5; i <= NF; i++) cmd = cmd " " $i; who = who sprintf(", %s %.0f", cmd, $2) }
    END {
      printf "  system (not in the sum): %s\n", sys ? substr(sys, 3) : "below the top 8"
      printf "  foreign CPU: %.0f%% of a core%s\n", sum, who ? " (" substr(who, 3) ")" : ""
      if (label == "before" && sum > lim) printf "dirty: before: foreign CPU %.0f%% of a core > %d%% (%s)\n", sum, lim, substr(who, 3) }'
}
