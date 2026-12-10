# B12. Prefill: Metal-слоты экспертов (по образцу BigMoeOnEdge) + G9 в их decode

**Зависит от:** B11 (влит 2026-12-10).

## Задача

B11 (`docs/tasks/B11-bigmoeonedge.md`, «Итог»): prefill BigMoeOnEdge на нашей модели быстрее `./serve.sh` на 2k +38…56%, 8k +16…29% (и при KV f16). Главный их механизм — **слоты**: два слоя экспертов в буферах Metal; пока GPU считает слой L из одного, 8 потоков читают (`F_NOCACHE`) экспертов L+1 прямо во второй (`core/src/moe/device_arena.cpp`, `core/src/engine/prefill_path.cpp`; Apache-2.0). Чтение вперёд у нас уже есть (A16), поэтому неизвестно, сколько их отрыва даёт именно запись прямо в Metal-буфер. Их сборка и исходники — `.claude/worktrees/task-B11-bigmoeonedge/research/repos/bigmoeonedge/src` (читать и запускать оттуда, не копировать).

1. **Профиль нашего prefill** (дёшево, сначала): в `serve.sh`-режиме (A16, `-ub 4096`) и с `-ub 1024` — сколько времени prefill 2k/8k уходит на доставку экспертов к GPU (копия/загрузка в Metal-буферы, `op_offload` весов MoE, ожидания на её синхронизации) против вычислений Metal и чтения с SSD. Метод на выбор: таймеры в `common/expert-stream` / `ggml-backend` за флагом, Metal System Trace, счётчики байт.
2. **Развилка:** доставка < 15% времени prefill — слоты не писать, написать main с разложением и что ещё отличает их путь (их ubatch 1024 и 8 потоков чтения, их порядок узлов). ≥ 15% — шаг 3.
3. **Слоты в нашем форке** (за переменной окружения, по умолчанию выкл.): узкий вариант под `qwen4exp` + Metal в `common/expert-stream`: два резидентных Metal-буфера под экспертов слоя, фоновая запись L+1 (выбранные роутером на прошлом ubatch + недостающие на узле роутинга, как у них), подмена источника весов MoE для слоя. Память: 2 × ~0,5 ГБ + ~0,1 ГБ, только на prefill; проверить wired/swap и правило «Скрытые копии весов».
4. **G9 в их decode** (параллельно, дёшево): наш NEON `vec_dot_bf16` (форк, `GGML_BF16_NEON`) в их `ggml/src/ggml-cpu/vec.cpp`, их stream-режим на CPU против `./serve.sh`, decode 256 × 3, 3 раунда. Если они с G9 быстрее нас на decode ≥ 10% — разложить их decode-путь их флагами (RAM-кэш 4,4 ГБ против кэша страниц, 8 потоков против 4) и написать main.

## Решения грилинга

**Ветка:** `task/B12-prefill-slots` + одноимённая в форке (`--fork`, сборка — первой, под `./heavy.sh`).
**Модель кодера:** Sonnet 5.5, effort high.
- Слоты — чисто системное изменение: при одинаковом пути вычислений токены и PPL `--chunks 1` обязаны совпасть с `serve.sh` бит в бит; если подмена буфера меняет путь (другие ядра Metal) — показать расхождение, PPL `--chunks 8` и top-1 (бюджет +3% / ≥ 90%).
- Метрики — `bench_server.sh` (генерация 256 × 3, prefill/TTFT 2k/8k), ≥ 3 раунда чередованием; полные серии — при `.clean-window` (сейчас стоит; фон фиксировать). Decode не должен просесть.
- Их код — образец (Apache-2.0): копировать куски можно со ссылкой на файл и коммит `25e15baf3`.
- Ревью — один субагент (Sonnet 5.5 high) по диффу основного репо и форка перед сдачей.

### Читать
- `CLAUDE.md`; `IMPROVEMENTS.md` — «Состояние на сейчас — Qwen4»; «Итоги» `docs/tasks/B11-bigmoeonedge.md`, `A16-prefill-overlap.md`, `G18-server-engine.md`, `G8-A6-prefill-metal.md`, `G20-Q10-decode-bf16-topk.md`.
- У них: `docs/moe-streaming.md`, `docs/prefetch.md`, `core/src/moe/device_arena.cpp`, `core/src/engine/prefill_path.cpp`.
- `docs/agents/workflow.md` — «Блокировка», «Проверки».

### Отчёт
«## Итог»: профиль prefill (доля доставки к GPU), вердикт по слотам с цифрами, G9-в-их-decode A/B, что предлагаешь. Готово — `cmux agent message <surface main> "B12: готово, Итог в docs/tasks/B12-prefill-slots.md"`. `IMPROVEMENTS.md` не править.
