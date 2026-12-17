#!/bin/bash
# Apple Silicon setup: clone + build our llama.cpp fork (branch inference-llm), then fetch the model.
# Needs: Xcode command line tools, cmake, git, ~40 GB free disk. Usage: scripts/setup-mac.sh
set -euo pipefail
cd "$(dirname "$0")/.."

[[ $(uname -sm) == "Darwin arm64" ]] || { echo "This track is for Apple Silicon Macs only."; exit 1; }
for t in git cmake curl; do command -v $t >/dev/null || { echo "missing: $t (brew install $t)"; exit 1; }; done

if [[ ! -d llama.cpp/.git ]]; then
  git clone --depth 1 --branch inference-llm https://github.com/NurmukhamedKZ/llama.cpp.git llama.cpp
fi
cmake -S llama.cpp -B llama.cpp/build -DCMAKE_BUILD_TYPE=Release -DGGML_METAL=ON -DLLAMA_CURL=OFF -DLLAMA_BUILD_TESTS=OFF
cmake --build llama.cpp/build -j "$(sysctl -n hw.ncpu)" --target llama-server

scripts/get_model.sh
echo
echo "Ready. Start the server with: scripts/run-mac.sh"
