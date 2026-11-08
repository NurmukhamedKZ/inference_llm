#!/bin/zsh
# Ask the model one question in the best mode and stream every token it sees, as it comes:
# the whole chat-templated prompt (<|im_start|>, <think>…), then each generated token, <|im_end|> included.
#   ./ask.sh [-t] [-r] [-c] "вопрос" [max tokens, default 400, with -r 2000]
#   -t: each token in [brackets], so token boundaries are visible
#   -r: thinking mode (open <think>, the card's thinking sampling)
#   -c: prompt on the CPU, without G12 (by default the prompt runs in its own Metal context, then freed:
#       +32% on 2048 tokens, ~10% slower on prompts of tens of tokens)
# Speed at the end; the engine log goes to $TMPDIR/ask.stderr, its JSON line to $TMPDIR/ask.json.
flags=() n=400 g12=(--offload-core --prefill-ctx --gen-ubatch 512)
while [[ $1 == -[trc] ]]; do
  case $1 in
    -t) flags+=(--show-split) ;;
    -r) flags+=(--think); n=2000 ;;
    -c) g12=() ;;
  esac
  shift
done
(( $# )) || { print -u2 'usage: ./ask.sh [-t] [-r] [-c] "вопрос" [max tokens]'; exit 2; }
cd ${0:A:h}
q=${1//$'\n'/\\n}  # prompts file: one per line, \n = newline
log=${TMPDIR:-/tmp/}
./heavy.sh build/stream_bench -m models/UD-Q2_K_XL/Qwen3.8-Flash-Next-UD-Q2_K_XL-00001-of-00004.gguf \
  -p <(print -r -- $q) --prompts 0-0 -n ${2:-$n} --mode hybrid --pin --no-expert-prefetch --ecores 4 \
  --show /dev/fd/3 $g12 $flags 3>&1 > ${log}ask.json 2> ${log}ask.stderr || { print -u2 "failed, see ${log}ask.stderr"; exit 1; }
python3 -c '
import json, sys
j = json.load(open(sys.argv[1]))
print("[prompt %d tok, %.1f s | answer %d tok, %.2f tok/s]" % (j["pp_tokens"], j["pp_s"], j["tg_tokens"], j["tg_tps"]))' ${log}ask.json
