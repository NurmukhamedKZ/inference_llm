# G19. `stream_bench`: разрез callback после слитого ядра topk-moe

**Зависит от:** G18 (выполнено: «Итог» `docs/tasks/G18-server-engine.md`, раздел «Качество»; код — форк `common/expert-stream.cpp`).

## Задача

`stream_bench` просит у графа тензор `ffn_moe_topk-L`. На батче ≥ 32 маршрутизация идёт на Metal одним слитым ядром `GGML_METAL_FUSION_TOPK_MOE`; разрез графа в его середине слияние отключает и меняет округление prefill. Кодер G18 это нашёл (`results/g18-ppl-20261109-051813`) и исправил в форке: разрез после конца цепочки, на `ffn_moe_weights_norm-L (reshaped)` (сразу перед `MUL_MAT_ID`), с откатом на `topk`, если такого тензора нет.
Следствие для `stream_bench`: ΔPPL +0,0072 к llama.cpp с G8 (4,5691 против 4,5619) и +0,0019 без G8 (4,5707 против 4,5688). Правило `CLAUDE.md`: ΔPPL ≤ 0.

Сделать то же в `on_tensor` `stream_bench.cpp`: взять решение из `llama.cpp/common/expert-stream.cpp` (как выбирается тензор и откат), без изменения остального.

## Критерий готовности
- PPL `--chunks 1`: **7.6777** (раньше 7.6789); с `--offload-core`: 7.7160; `--chunks 8`: 4.5688 и 4.5619 (G8) — совпадение с llama.cpp без callback.
- Генерация (3 × 48, `--force`/токены) бит в бит с прежним `stream_bench`.
- Скорость: короткий A/B чередованием (лучший режим до / после) в пределах шума.
- Вердикт ✅ / ❌.

## Решения грилинга
**Ветка:** `task/G19-stream-bench-cut`, worktree `.claude/worktrees/task-G19-stream-bench-cut` (без `--fork`; форк не трогать).
**Effort:** `high`.
- Читать: `CLAUDE.md`, `docs/agents/workflow.md` («Проверки», «Блокировка»), «Итог» G18 («Качество»), `llama.cpp/common/expert-stream.cpp`.
- **`./serve.sh` может держать `heavy.sh`** (сервер для pi). Нужна блокировка — напиши main, он спросит пользователя; сам сервер не убивай.
- Новые эталоны PPL запиши в «Итог» (docs и `IMPROVEMENTS.md` правит main).
- Готово — `cmux agent message <surface main> "G19: готово, Итог в docs/tasks/G19-stream-bench-cut.md"`.
