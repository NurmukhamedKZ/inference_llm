#!/bin/zsh
# Обмен ветками с Windows-кодером (docs/agents/workflow.md, «Windows-кодер»).
# Рабочая копия на Windows: D:\work\inference_llm (receive.denyCurrentBranch=updateInstead).
#   ./wingit.sh push <ветка>   — отдать ветку (и main) на Windows
#   ./wingit.sh pull <ветка>   — забрать ветку с Windows в локальную ветку с тем же именем (только fast-forward)
# Транспорт ext:: — потому что cmd на Windows ломает кавычки обычного ssh-URL git'а.
# Разрешение ext даётся только этой команде (-c), не в конфиге репозитория.
set -eu
R="ext::ssh -o BatchMode=yes windows-ml %S D:/work/inference_llm"
g() { git -c protocol.ext.allow=always "$@"; }
case "${1-}" in
  push) g push "$R" main ${2:#main} ;;  # ${2:#main} — пусто, если ветка и есть main
  pull) g fetch "$R" "$2:$2" ;;
  *) echo "usage: $0 push|pull <ветка>" >&2; exit 2 ;;
esac
