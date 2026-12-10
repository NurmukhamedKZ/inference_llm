#!/bin/zsh
# B11: perplexity of BigMoeOnEdge on our 8 x 512 chunks (run from the worktree root, under heavy.sh).
# Reference (llama-perplexity, our fork): 7.8363 (core CPU + experts Metal), 7.8544 all CPU.
B=research/repos/bigmoeonedge
M=models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf
DIR=results/b11-ppl-$(date +%Y%m%d-%H%M%S); mkdir -p $DIR
python3 /private/tmp/claude-501/s/882933991530/scratchpad/ppl_chunks.py $B/ppl > $DIR/chunks.txt || exit 1
cat $DIR/chunks.txt
base=($B/src/build/bin/bmoe-cli -m $M --routing-dir '' -t 8 --moe-stream --cache-mb 4400 --dense-weights pinned
      --dense-mapped 'token_embd.weight;per_layer_token_embd.weight' -c 528 --ubatch 512 --ppl-list $B/ppl/list.txt --ppl-skip 256)
run() {  # run <name> <extra flags...>
  local n=$1; shift
  print -r -- "$base $*" > $DIR/$n.cmd
  local s0=$(sysctl -n vm.swapusage)
  "${base[@]}" "$@" > $DIR/$n.log 2>&1
  echo "$n: exit $?  swap before: $s0  after: $(sysctl -n vm.swapusage)" | tee -a $DIR/meta.txt
}
run cpu-kv-f16 -ctk f16 -ctv f16
run cpu-kv-q8
run metal-kv-q8 --prefill-device MTL0
echo $DIR
