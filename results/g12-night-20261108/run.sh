#!/bin/zsh
# G12-D5-G14 night series (main 2026-11-07): fork rebuild after merging G16, no-flag path check,
# generation 48 1-3 alternating, prefill 2048 x3, D5 dialogs. Each heavy step takes heavy.sh itself.
set -u
cd ${0:A:h}/../..
D=results/g12-night-20261108
M=models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf
B="hybrid --pin --no-expert-prefetch"; E="$B --ecores 4"; G="$E --offload-core --prefill-ctx --gen-ubatch 512"
until [ $(date +%H) -lt 8 ]; do sleep 300; done
echo "start $(date)"
./heavy.sh zsh -c 'cd llama.cpp && cmake --build build -j 8 --target llama-bench llama-perplexity llama-cli llama-completion llama-tokenize llama-server' > $D/build.log 2>&1 || { echo "fork build failed: no series"; exit 1; }
echo "fork build ok $(git -C llama.cpp rev-parse --short HEAD)"
clang++ -std=c++17 -O2 -DACCELERATE_NEW_LAPACK stream_bench.cpp -framework Accelerate -Illama.cpp/include -Illama.cpp/ggml/include \
  -Lllama.cpp/build/bin -lllama -lggml -lggml-base -Wl,-rpath,$PWD/llama.cpp/build/bin -o build/stream_bench || { echo "stream_bench build failed: no series"; exit 1; }
# checks before the series (main): smoke, then PPL of the no-flag path; a mismatch = no series
./heavy.sh zsh -c "build/stream_bench -m $M -p data/trace_prompts.txt --mode $B -n 8 --prompts 1-1 > $D/smoke.json 2> $D/smoke.stderr"
grep -q '"tg_tps":[1-9]' $D/smoke.json || { echo "smoke failed: $(cat $D/smoke.json) - no series"; exit 1; }
echo "smoke ok: $(grep -o '"tg_tps":[0-9.]*' $D/smoke.json)"
./heavy.sh zsh -c "build/stream_bench -m $M --mode $B --ppl data/quality.txt --chunks 1 > $D/ppl1.json 2> $D/ppl1.stderr"
grep -q '"ppl":7.6789' $D/ppl1.json || { echo "PPL mismatch (want 7.6789): $(cat $D/ppl1.json) - no series"; exit 1; }
echo "ppl1 ok: 7.6789"
./bench_stream.sh $M 48 1-3 -- "$B" "$E" "$G" "$E" "$G" 2>&1 | grep -v "still waiting" | tail -8; echo "gen done $(date)"
PROMPTS=data/prefill_prompts.txt ./bench_stream.sh $M 8 1-2 -- "$E" "$G" "$E" "$G" "$E" "$G" 2>&1 | grep -v "still waiting" | tail -3; echo "prefill done $(date)"
for v in E G; do
  ./heavy.sh zsh -c "vm_stat > $D/d5-$v.vm_before; build/stream_bench -m $M -p data/prefill_prompts.txt --dialog data/dialog_turn2.txt --prompts 0-2 -n 32 --warmup 1 --mode ${(P)v} -o $D/d5-$v.tsv > $D/d5-$v.json 2> $D/d5-$v.stderr; echo \$? > $D/d5-$v.exit; vm_stat > $D/d5-$v.vm_after"
  echo "d5 $v exit $(cat $D/d5-$v.exit)"; grep dialog $D/d5-$v.json
done
echo "end $(date)"
