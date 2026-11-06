#!/bin/zsh
# A git worktree per coder, with the model and the other big untracked data linked in.
# Usage: ./worktree.sh <branch> [--fork]   create .claude/worktrees/<branch, / -> ->, branch from main
#        ./worktree.sh --rm <branch>       remove that worktree (and its fork worktree); branches stay
#   e.g. ./worktree.sh task/C2-own-cache --fork
#        ./worktree.sh --rm task/C2-own-cache
#
# Works from the main tree or any worktree. Everything git ignores in the main tree (models/,
# data/vocab.gguf, results/**/*.bin, *.kld, sources/, research/repos/ ...) becomes a symlink to the
# main tree's copy, except build/ (each worktree builds its own stream_bench) and llama.cpp/:
#   without --fork  llama.cpp -> the main fork, its build is shared and only read;
#   with --fork     git worktree of the fork on a branch of the same name from inference-llm.
#                   Its build is heavy: run the printed command (under heavy.sh) before stream_bench.
# --rm refuses (git worktree remove) while a worktree has uncommitted or untracked files: commit
# or delete them first. Branches are deleted by main after the merge.
set -euo pipefail
ROOT=$(git -C ${0:A:h} rev-parse --path-format=absolute --git-common-dir); ROOT=${ROOT:h}
SKIP='^build/|(^|/)(__pycache__/|\.DS_Store)$'  # ignored, but per tree: never linked, safe to delete

if [[ ${1:-} == --rm ]]; then
  BRANCH=${2:?usage: $0 --rm <branch>}; WT=$ROOT/.claude/worktrees/${BRANCH//\//-}
  [[ -d $WT ]] || { print -u2 "no worktree $WT"; exit 1; }
  ours() { [[ -L $1 && $(readlink $1) == $ROOT/* ]]; }  # a symlink made by this script
  fork=; [[ -d $WT/llama.cpp && ! -L $WT/llama.cpp ]] && fork=$WT/llama.cpp
  # check both trees before touching anything, so a refusal leaves the worktree as it was
  # ignored files too: git worktree remove deletes them silently (new trace *.bin, *.kld)
  dirty=$(git -C $WT status --porcelain | while IFS= read -r l; do
            [[ $l == '?? '* ]] && ours $WT/${${l#?? }%/} || print -r -- "$l"; done
          git -C $WT ls-files --others --ignored --exclude-standard --directory | while read -r p; do
            [[ $p =~ $SKIP || $p == llama.cpp/ ]] || ours $WT/${p%/} || print -r -- "!! $p"; done
          [[ -z $fork ]] || git -C $fork status --porcelain | sed 's|^|llama.cpp: |')
  [[ -z $dirty ]] || { print -u2 "$WT has files git would lose, commit, move to $ROOT or delete them:\n$dirty"; exit 1; }
  [[ -z $fork ]] || git -C $ROOT/llama.cpp worktree remove $fork
  for l in $WT/**/*(N@D); do ours $l && rm $l; done
  git -C $ROOT worktree remove $WT
  print "removed $WT (branch $BRANCH kept)"
  exit
fi

BRANCH=${1:?usage: $0 <branch> [--fork] | --rm <branch>}; FORK=${2:-}
[[ -z $FORK || $FORK == --fork ]] || { print -u2 "unknown flag $FORK"; exit 2; }
WT=$ROOT/.claude/worktrees/${BRANCH//\//-}
git -C $ROOT worktree add $WT -b $BRANCH main

git -C $ROOT ls-files --others --ignored --exclude-standard --directory \
  | { grep -vE "$SKIP|^(llama\.cpp|\.claude)/" || true; } \
  | while read -r p; do
      p=${p%/}
      [[ -e $WT/$p || -L $WT/$p ]] && continue
      mkdir -p $WT/${p:h}
      ln -s $ROOT/$p $WT/$p
      print "link $p"
    done
mkdir -p $WT/build

if [[ -n $FORK ]]; then
  git -C $ROOT/llama.cpp worktree add $WT/llama.cpp -b $BRANCH inference-llm
  print "fork worktree $WT/llama.cpp on $BRANCH; build it (heavy) before stream_bench:"
  print "  cd $WT && ./heavy.sh zsh -c 'cd llama.cpp && cmake -B build -DCMAKE_BUILD_TYPE=Release -DGGML_METAL=ON -DLLAMA_CURL=OFF -DLLAMA_BUILD_TESTS=OFF && cmake --build build -j 8 --target llama-bench llama-perplexity llama-cli llama-completion llama-tokenize llama-server'"
else
  ln -s $ROOT/llama.cpp $WT/llama.cpp
  print "link llama.cpp (main fork, shared build)"
fi
print "worktree $WT on $BRANCH"
