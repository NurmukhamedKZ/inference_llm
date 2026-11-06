llama-bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf -t 4 -r 3 -p 128 -n 32 -lm mmap --repack 0 -o jsonl -ngl 99 --n-cpu-moe 99
