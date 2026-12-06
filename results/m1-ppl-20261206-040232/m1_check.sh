#!/bin/zsh
# M1 quality checks on Qwen4-35B-A3B, run under the lock: ./heavy.sh ./m1_check.sh
# llama.cpp PPL references (the bench_quality.sh config, and stream_bench's CPU config with and without the
# G8 flag), then stream_bench --ppl of none / hybrid / the best mode at 1 and 8 chunks.
set -u
M=models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf
R=results/m1-ppl-$(date +%Y%m%d-%H%M%S)
mkdir -p $R
cp $0 $R/
BIN=llama.cpp/build/bin
BEST=(hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512)
snap() { vm_stat > $R/$1.vm_$2; sysctl -n vm.swapusage > $R/$1.swap_$2; }
lp() {  # name env... -- extra flags: llama-perplexity in stream_bench's model setup (all on the CPU, mmap, no repack)
  local n=$1; shift
  local envs=(); while [[ $1 != -- ]]; do envs+=$1; shift; done; shift
  snap $n before
  env $envs $BIN/llama-perplexity -m $M -f data/quality.txt -c 512 --chunks 8 -t 4 -lm mmap --no-repack -ngl 0 "$@" > $R/$n.log 2>&1
  echo $? > $R/$n.exit; snap $n after
  echo "$n: $(grep -oE '\[1\][0-9.]+' $R/$n.log) final $(grep -oE 'Final estimate: PPL = [0-9.]+' $R/$n.log)" | tee -a $R/ppl.txt
}
sb() {  # name chunks mode args...: stream_bench --ppl
  local n=$1 c=$2; shift 2
  snap $n before
  build/stream_bench -m $M --ppl data/quality.txt --chunks $c --mode "$@" > $R/$n.json 2> $R/$n.stderr
  echo $? > $R/$n.exit; snap $n after
  echo "$n: $(grep -o '"ppl":[0-9.]*' $R/$n.json) exit $(cat $R/$n.exit)" | tee -a $R/ppl.txt
}
QUALITY_BASE=results/quality-base-qwen4 LLAMA_BIN_DIR=$BIN ./bench_quality.sh $M | tee -a $R/ppl.txt
lp llama-cpu --
lp llama-cpu-g8 GGML_SCHED_OFFLOAD_ACCEL=1 --
sb none1 1 none
sb none8 8 none
sb hybrid1 1 hybrid --pin
sb hybrid8 8 hybrid --pin
sb best1 1 $BEST
sb best8 8 $BEST
grep -h "comes before the routing chain" $R/*.stderr && echo "FALLBACK HIT" | tee -a $R/ppl.txt
grep -h "mlock failed" $R/*.stderr | tee -a $R/ppl.txt
echo "saved to $R"
