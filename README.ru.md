# inference_llm: MoE-модель, которая больше оперативной памяти

Запуск **Qwen4-35B-A3B** (36 ГБ в `Q4_K_M`, ~3B активных параметров на токен) на машине с **16 ГБ памяти**: эксперты
стримятся с SSD, в памяти держится только горячая часть. Полное описание — в [README.md](README.md) (на английском);
здесь короткая версия.

Два трека; в обоих получается OpenAI-совместимый API и веб-чат на `http://127.0.0.1:8080`.

**Apple Silicon (16 ГБ)** — наш форк llama.cpp на Metal:

```bash
git clone https://github.com/NurmukhamedKZ/inference_llm && cd inference_llm
scripts/setup-mac.sh   # клонирует и собирает форк, скачивает и проверяет модель (36 ГБ)
scripts/run-mac.sh     # сервер на http://127.0.0.1:8080
```

На MacBook Air M4: decode 4,94 → ~10,7 ток/с, prefill 2k 14 → ~124 ток/с (первый токен через 17 с вместо 146 с).

**Windows + видеокарта NVIDIA** — модель качается `scripts\get_model.ps1`, дальше два пути:
обычный llama.cpp с CUDA (проще всего, форк не нужен) или Strata с нашим конфигом
(`windows\setup-strata.ps1` + `windows\run-strata.ps1`, быстрее). Команды и цифры — в [README.md](README.md).

Журнал всех идей ускорения с вердиктами и цифрами — [IMPROVEMENTS.md](IMPROVEMENTS.md). Отчёт по Windows/Strata —
[docs/strata-windows-session-2026-12-14.md](docs/strata-windows-session-2026-12-14.md). Лицензия — MIT.

Модель — «uncensored» (с убранными отказами) вариант Qwen4-35B-A3B; ответственность за использование на вас.
