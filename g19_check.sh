#!/bin/zsh
# G19 checks, run under the lock: ./heavy.sh ./g19_check.sh
# PPL of the new cut (none / hybrid, with and without --offload-core, 1 and 8 chunks), then a short A/B of
# the best mode, old binary (build/stream_bench_old, the parent commit) and new alternating; tokens compared.
set -u
M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
R=results/g19-$(date +%Y%m%d-%H%M%S)
mkdir -p $R
NEW=build/stream_bench.g19new; cp build/stream_bench $NEW
ppl() {  # name chunks args...
  local n=$1 c=$2; shift 2
  vm_stat > $R/$n.vm_before; sysctl -n vm.swapusage > $R/$n.swap_before
  $NEW -m $M --ppl data/quality.txt --chunks $c "$@" > $R/$n.json 2> $R/$n.stderr
  echo $? > $R/$n.exit
  vm_stat > $R/$n.vm_after; sysctl -n vm.swapusage > $R/$n.swap_after
  echo "$n: $(grep -o '"ppl":[0-9.]*' $R/$n.json)" | tee -a $R/ppl.txt
}
ppl none1 1 --mode none
ppl hybrid1 1 --mode hybrid
ppl g8-hybrid1 1 --mode hybrid --offload-core
ppl hybrid8 8 --mode hybrid
ppl g8-hybrid8 8 --mode hybrid --offload-core
grep -h "comes before the routing chain" $R/*.stderr && echo "FALLBACK HIT" | tee -a $R/ppl.txt

BEST="hybrid --pin --no-expert-prefetch --ecores 4 --offload-core --prefill-ctx --gen-ubatch 512"
for v in old new old new; do
  if [[ $v == old ]]; then cp build/stream_bench_old build/stream_bench; else cp $NEW build/stream_bench; fi
  ./bench_stream.sh $M 48 1-3 -- "$BEST" 2>&1 | tail -3
  d=$(ls -td results/stream-* | head -1)
  echo "$v $d" | tee -a $R/ab.txt
done
cp $NEW build/stream_bench; rm -f $NEW
