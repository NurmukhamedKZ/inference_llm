build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -p data/trace_prompts.txt --mode observe --pin --fixed --no-expert-prefetch --rs-view --tpool 50 -n 300 --prompts 1-1 -o results/g11-prof-20261107-015306/floor.tsv
sample 7325 15 1 at 01:55:08
