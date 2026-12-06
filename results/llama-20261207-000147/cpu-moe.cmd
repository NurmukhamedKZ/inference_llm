llama.cpp/build/bin/llama-bench -m models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf -t 4 -r 3 -p 128 -n 32 -lm mmap --repack 0 -o jsonl -ngl 99 --n-cpu-moe 99
