#!/bin/bash
# Download Qwen4-35B-A3B-Uncensored Q4_K_M (36 GB), resumable, verified by SHA-256.
# `hf download` (xet) hung at 99% and left holes in the file, so: plain curl, resume in a loop,
# check size + SHA-256, and only then rename. Usage: scripts/get_model.sh [dest]
# Overrides (used for testing): MODEL_URL, MODEL_SHA256, MODEL_SIZE.
set -euo pipefail
cd "$(dirname "$0")/.."

URL=${MODEL_URL:-https://huggingface.co/OpenUncensored/Qwen4-35B-A3B-Uncensored-GGUF/resolve/main/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf}
SHA=${MODEL_SHA256:-15de1f950864ffa55ab2dcfe1da06addb69cff87e83538afed2165024d329e05}
SIZE=${MODEL_SIZE:-36007915296}
DEST=${1:-models/Qwen4-35B-A3B-Uncensored/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf}

sha256() { if command -v sha256sum >/dev/null; then sha256sum "$1"; else shasum -a 256 "$1"; fi | cut -d' ' -f1; }
size() { stat -f %z "$1" 2>/dev/null || stat -c %s "$1"; }

mkdir -p "$(dirname "$DEST")"
if [[ -f $DEST ]]; then
  echo "found $DEST, verifying SHA-256 ..."
  [[ $(sha256 "$DEST") == "$SHA" ]] && { echo "OK, nothing to download"; exit 0; }
  echo "existing file does not match, re-downloading as $DEST.part"
fi

# ~40 GB needed (model + room to breathe); skipped when SIZE is overridden for a test
if [[ -z ${MODEL_SIZE:-} ]]; then
  free_kb=$(df -k "$(dirname "$DEST")" | awk 'NR==2{print $4}')
  (( free_kb > 40*1024*1024 )) || { echo "need ~40 GB free in $(dirname "$DEST")"; exit 1; }
fi

for try in $(seq 1 50); do
  curl -C - -L --fail --retry 3 -o "$DEST.part" "$URL" && break
  echo "curl failed (attempt $try), resuming in 5 s ..."; sleep 5
done

[[ $(size "$DEST.part") == "$SIZE" ]] || { echo "size mismatch: $(size "$DEST.part") != $SIZE"; exit 1; }
echo "verifying SHA-256 ..."
[[ $(sha256 "$DEST.part") == "$SHA" ]] || { echo "SHA-256 mismatch, file kept as $DEST.part"; exit 1; }
mv "$DEST.part" "$DEST"
echo "done: $DEST"
