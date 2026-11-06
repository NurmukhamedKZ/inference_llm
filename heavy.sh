#!/bin/zsh
# Run a heavy command (model, bench_*, fork build) strictly one at a time across all worktrees.
# Usage: ./heavy.sh <command...>     wait for the lock, then run the command holding it
#        ./heavy.sh --selftest       check the lock itself on dummy commands
#   e.g. ./heavy.sh build/stream_bench -m $M --mode hybrid --pin --ppl data/quality.txt --chunks 1
#        ./heavy.sh zsh -c 'cd llama.cpp && cmake --build build -j 8 --target llama-bench'
#
# Lock: fcntl lock on $(git common dir)/heavy.lock - one file for every worktree, not tracked.
# The lock is taken, then the command is exec'd in the same process, so the command itself holds
# it: it is released by the kernel when that process exits or is killed (kill -9 too, no cleanup).
# fcntl locks are not inherited by children, so a stray background child of the command (a
# monitor loop left by kill -9) does not keep it. The file's text is the holder: pid, since, command.
# A waiter prints the holder every 30 s (HEAVY_LOCK_REPORT seconds) and never gives up.
# Nested calls (bench_stream.sh inside ./heavy.sh ...) see HEAVY_LOCK_HELD and just run.
# The command gets HEAVY_LOCK_WAITED (seconds) and HEAVY_LOCK_BUSY (who held it, if anyone)
# for meta.txt. HEAVY_LOCK_FILE overrides the lock path (the self-test uses its own).
set -euo pipefail
HERE=${0:A:h}

if [[ ${1:-} != --selftest ]]; then
  (( $# )) || { print -u2 "usage: $0 <command...> | --selftest"; exit 2; }
  [[ -n ${HEAVY_LOCK_HELD:-} ]] && exec "$@"
  : ${HEAVY_LOCK_FILE:=$(git -C $HERE rev-parse --path-format=absolute --git-common-dir)/heavy.lock}
  exec python3 -I -c '
import fcntl, os, signal, sys, time
path, cmd = sys.argv[1], sys.argv[2:]
every = float(os.environ.get("HEAVY_LOCK_REPORT", "30"))
fd = os.open(path, os.O_RDWR | os.O_CREAT, 0o644)
os.set_inheritable(fd, True)  # the lock lives as long as this fd stays open in the exec-ed command
t0 = time.time()
def holder():
    return os.pread(fd, 4096, 0).decode(errors="replace").strip() or "?"
busy = ""
try:
    fcntl.lockf(fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
except OSError:
    busy = holder()
    print(f"heavy.sh: lock busy, waiting: {busy}", file=sys.stderr, flush=True)
    def report(*_):
        print(f"heavy.sh: still waiting {time.time() - t0:.0f} s: {holder()}", file=sys.stderr, flush=True)
    signal.signal(signal.SIGALRM, report)
    signal.setitimer(signal.ITIMER_REAL, every, every)
    fcntl.lockf(fd, fcntl.LOCK_EX)  # blocks; the alarm handler returns, so the call resumes
    signal.setitimer(signal.ITIMER_REAL, 0)
    signal.signal(signal.SIGALRM, signal.SIG_DFL)
waited = round(time.time() - t0)
if busy:
    print(f"heavy.sh: got the lock after {waited} s", file=sys.stderr, flush=True)
os.ftruncate(fd, 0)
since, line = time.strftime("%F %T"), " ".join(cmd)
os.pwrite(fd, f"pid {os.getpid()}, since {since}, {line}\n".encode(), 0)
os.environ.update(HEAVY_LOCK_HELD=path, HEAVY_LOCK_WAITED=str(waited), HEAVY_LOCK_BUSY=busy)
for s in (signal.SIGPIPE, signal.SIGXFSZ):  # python ignores these, exec would pass SIG_IGN on
    signal.signal(s, signal.SIG_DFL)
try:
    os.execvp(cmd[0], cmd)
except OSError as e:
    sys.exit(f"heavy.sh: {cmd[0]}: {e.strerror}")
' $HEAVY_LOCK_FILE "$@"
fi

# --- self-test: serialization, kill -9 of the holder, stray child, nested call, wait report ---
T=$(mktemp -d); trap 'kill $(jobs -p) 2>/dev/null; rm -rf $T' EXIT
export HEAVY_LOCK_FILE=$T/heavy.lock HEAVY_LOCK_REPORT=1
unset HEAVY_LOCK_HELD
H=$HERE/heavy.sh
fail() { print -u2 "FAIL: $*"; exit 1; }
held() { ! python3 -I -c 'import fcntl,os,sys; fcntl.lockf(os.open(sys.argv[1], os.O_RDWR), fcntl.LOCK_EX|fcntl.LOCK_NB)' $HEAVY_LOCK_FILE 2>/dev/null; }
wait_held() { for _ in {1..50}; do held && return; sleep 0.1; done; fail "lock never taken"; }
# within(sec, pid): pid exits within sec seconds
within() { for _ in {1..$(( $1 * 10 ))}; do kill -0 $2 2>/dev/null || return 0; sleep 0.1; done; return 1; }

# 1. two holders run one after the other, never interleaved
$H sh -c "echo start >> $T/log; sleep 1; echo end >> $T/log" & a=$!
wait_held
$H sh -c "echo start >> $T/log; sleep 1; echo end >> $T/log" 2> $T/wait1 & b=$!
wait $a $b
[[ $(tr '\n' ' ' < $T/log) == "start end start end " ]] || fail "interleaved: $(< $T/log)"
grep -q "lock busy, waiting: pid $a, since" $T/wait1 || fail "no holder in wait message: $(< $T/wait1)"
print "ok   serialized, waiter named holder pid $a"

# 2. kill -9 of the holder: the waiter goes on at once, nothing to clean up
$H sleep 30 & a=$!
wait_held
$H sh -c 'echo $HEAVY_LOCK_WAITED > '$T/waited 2> $T/wait2 & b=$!
sleep 2.2
grep -q "still waiting" $T/wait2 || fail "no periodic report: $(< $T/wait2)"
kill -9 $a
within 2 $b || fail "waiter still blocked after kill -9 of holder"
wait $b || fail "waiter exit $?"
(( $(< $T/waited) >= 2 )) || fail "HEAVY_LOCK_WAITED=$(< $T/waited)"
print "ok   kill -9 released the lock, waiter reported every 1 s and waited $(< $T/waited) s"

# 3. a background child left behind by the killed holder does not keep the lock
$H sh -c "sleep 30 & echo \$! > $T/child; wait" & a=$!
wait_held
for _ in {1..50}; do [[ -s $T/child ]] && break; sleep 0.1; done
kill -9 $a
sleep 0.3
kill -0 $(< $T/child) || fail "stray child already gone, test proves nothing"
held && fail "stray child $(< $T/child) still holds the lock"
kill $(< $T/child)
print "ok   stray child of a killed holder does not hold the lock"

# 4. nested call inside the lock does not deadlock
$H $H $H true & a=$!
within 3 $a || fail "nested heavy.sh hangs"
wait $a || fail "nested exit $?"
held && fail "lock still held after nested run"
print "ok   nested call ran without waiting"

# 5. exit code of the command comes through
$H sh -c 'exit 7' && rc=0 || rc=$?
(( rc == 7 )) || fail "exit code $rc, want 7"
print "ok   exit code passed through"

# 6. signals reach the command as without heavy.sh (python ignores SIGPIPE/SIGXFSZ itself)
sig=$($H perl -e 'print join " ", map { $SIG{$_} // "DEFAULT" } qw(PIPE XFSZ)')
[[ $sig == "DEFAULT DEFAULT" ]] || fail "SIGPIPE SIGXFSZ in command: $sig"
print "ok   SIGPIPE and SIGXFSZ default in the command"
print "selftest passed"
