#!/bin/zsh
# pi end to end (G18): ./serve.sh [-o], then `pi -p` "прочитай note.txt и скажи, что в нём" in a fresh directory, twice
# (outside the project; two sessions: the 2nd shows whether the server reuses the 1st's system prompt), wall time of each, server stopped.
# Usage: ./bench_pi.sh [-o]   (-o: serve.sh's old mode). Logs: results/pi-e2e-<date>/ (server.log, pi-<n>.{out,time}, meta.txt).
set -u
cd ${0:A:h}
DIR=results/pi-e2e-$(date +%Y%m%d-%H%M%S)${1:+-old}
W=$(mktemp -d)  # outside the project: pi adds every CLAUDE.md / AGENTS.md of the parent directories to its prompt
mkdir -p $DIR
print "Сегодня в 15:00 созвон с командой по релизу 2.4. Принести: список багов, план тестирования." > $W/note.txt
source ./bench_bg.sh
{ echo "date: $(date '+%F %T %z')"; echo "mode: ./serve.sh ${1:-}"; echo "workdir: $W"; echo "swap: $(sysctl -n vm.swapusage)"; background before; } > $DIR/meta.txt
./serve.sh ${1:-} 8080 > $DIR/serve.out &
srv=$!
trap 'kill $srv 2>/dev/null' EXIT INT TERM  # Ctrl-C: no orphan server holding heavy.lock
until curl -sf http://127.0.0.1:8080/health >/dev/null; do kill -0 $srv 2>/dev/null || { echo "server died"; exit 1; }; sleep 2; done
for n in 1 2; do
  t0=$(date +%s)
  (cd $W && pi -p --provider qwen-local --model qwen3.8-flash-next --no-session "прочитай note.txt и скажи, что в нём") > $DIR/pi-$n.out 2>&1
  echo "exit $? wall $(( $(date +%s) - t0 )) s" | tee $DIR/pi-$n.time
done
kill $srv; wait $srv 2>/dev/null
cp $(sed -n "s/^log: //p" $DIR/serve.out) $DIR/
{ echo "swap after: $(sysctl -n vm.swapusage)"; background after; } >> $DIR/meta.txt
grep -E "prompt eval time|       eval time" $DIR/server.log | sed 's/^.*task/task/'
