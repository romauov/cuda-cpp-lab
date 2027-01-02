# M6. vLLM, инференс и экосистема (4–5 недель, ~28–34 ч)

> Старт: скопируй `common/templates/notes.md` и `worklog.md` сюда.
> **Сначала теория:** [`theory.md`](theory.md).

**Требует:** M1 (PyTorch, тензоры/профилировщик, prefill-математика), M2 (CUDA Toolkit,
VRAM 6 ГБ), M3 (профилирование `ncu`), M5 (roofline, prefill/decode).
**Даёт для:** M7 — сервис анонимизации зовёт LLM через OpenAI-совместимый API (локальный
vLLM или облако), его задержки и VRAM-бюджет уже понятны; M8 — расширение и своё ядро под
найденное в M7 узкое место; M9 — истории для интервью.

## Цель модуля

1. **Поднять и понимать локальный vLLM** на 6 ГБ (Qwen2.5-1.5B-Instruct — основной стенд,
   0.5B и AWQ — запасные варианты) и **облачный OpenAI-совместимый API**; уметь мерить и
   объяснять TTFT, tok/s, KV-кэш, prefix caching, батчинг и VRAM-бюджет.
2. **Ориентироваться в экосистеме**: когда хватит CUB/cuBLAS, как читать чужие ядра и
   PTX/SASS, что даёт WMMA/Tensor Core на sm_86, зачем Hopper-фичи (TMA, clusters) и
   стоит ли арендовать облако.

## Программа

### Неделя 1 — локальный vLLM на 6 ГБ

- поставить vLLM (pip, проверить совместимость с Toolkit/PyTorch) и поднять
  `Qwen2.5-1.5B-Instruct`; при нехватке VRAM — `Qwen2.5-0.5B-Instruct` или AWQ-квант;
- **посчитать бюджет VRAM:** веса 1.5B в fp16 ≈ 3.1 ГБ; KV-кэш (`2 · layers · kv_heads ·
  head_dim · 2 байта` на токен ≈ 28 КиБ/токен для 1.5B); контекст 4096 × 4 последовательности
  ≈ 450 МиБ; оверхед vLLM ≈ 0.5–1 ГБ. Учесть, что рядом живёт локальная NER (`rubert-tiny2`,
  ~0.3–0.5 ГБ) — выставить `--gpu-memory-utilization` ~0.7 и `--max-model-len`;
- запустить OpenAI-совместимый сервер vLLM, сделать запросы `curl`/Python (stream и без);
- зафиксировать в `worklog.md`: сколько VRAM занято, какие лимиты выставлены, сколько токенов/с
  и TTFT на промптах разной длины.

### Неделя 2 — облачный API, prefix caching и метрики

- подключить **облачный OpenAI-совместимый API** через `.env` (base URL, ключ, модель);
  переключаемый бэкенд: локальный vLLM / облако;
- **эксперимент prefix caching:** серия запросов с общим префиксом с `--enable-prefix-caching`
  и без; метрики `vllm:gpu_prefix_cache_*`, TTFT, `cached_tokens`, tok/s;
- **эксперимент `--kv-cache-dtype`** (fp8, если поддерживается версией/железом) и сравнение
  качества/скорости; честно записать, что получилось на sm_86;
- **батчинг/параллельные запросы:** 1, 2, 4 одновременных запроса, throughput vs latency;
- связать с prefill/decode из M1/M5: почему общий префикс и prefix cache критичны для
  агентной нагрузки (многotактные запуски с длинной общей историей); цифры — анонимизированно.

### Неделя 3 — библиотеки, чужие ядра, PTX/SASS, WMMA

- **CUB/Thrust (CCCL):** `cub::DeviceReduce` на своих данных vs своя редукция из M4;
  `cuBLAS`/`cuBLASLt`: когда библиотека выигрывает и когда пора писать своё;
- **критерии «своё ядро vs библиотека»** (3–4 условия своими словами);
- **чтение чужих ядер:** разбор 1–2 реальных примеров (CUB `DeviceReduce`, фрагмент
  flash-attention/WMMA-пример из доков): «что делает → как устроен → чему учусь»;
- **PTX/SASS:** `ptxas -v` на своих ядрах (регистры, spills), `ncu` → просмотр SASS,
  найти свои инструкции; обзорно inline PTX (`asm volatile`);
- **WMMA (`nvcuda::wmma`):** маленький FP16 GEMM на своём sm_86, сверка и замер против cuBLAS.

### Неделя 4 — Hopper/Blackwell и решение по облаку

- конспект современных архитектур: TMA (bulk tensor copy), mbarrier, thread block clusters,
  distributed shared memory, warp specialization — зачем придумали (латентность/память) и
  как меняется pipeline GEMM/attention;
- CUTLASS/CuTe обзор: layout/atom концептуально, зачем абстракция;
- **решение об аренде облака** (критерии проголосовать в `worklog.md`):
  - вакансии-цели упоминают Hopper/Blackwell-специфику?;
  - практика M5–M7 идёт легко без долгих застреваний?;
  - локальный vLLM-стенд не закрыл потребность «потрогать новое»?;
  - 2 «да» из 3 → арендуем на 1–2 недели и переписываем одно упражнение под sm_90;
    иначе остаёмся в теории до конца курса.

### Неделя 5 (запас) — интеграционная подготовка

- оформить локальный vLLM-стенд скриптом запуска (флаги, `.env`) и короткой README;
- собрать итоговый `worklog.md`: локальный vs облако, prefix caching, KV-dtype, VRAM,
  TTFT/tok/s, WMMA vs cuBLAS — готовый набор для M7 (выбор бэкенда сервиса) и M9 (интервью).

## Упражнения (`exercises/`)

1. `vllm-budget/` — расчёт KV-кэша и VRAM-бюджета для Qwen 1.5B/0.5B + rubert-tiny2; проверка
   на живом запуске vLLM (сколько реально занято).
2. `vllm-prefix-cache/` — experiment: prefix caching on/off, общий префикс, TTFT/tok/s/cached_tokens.
3. `cloud-vs-local/` — один и тот же запрос в облачный OpenAI-совместимый API и локальный vLLM,
   сравнение задержек и воспроизводимости.
4. `wmma-gemm/` — WMMA FP16 GEMM-пример на sm_86 + сверка/замер против cuBLAS.
5. `read-kernels/` — конспекты разбора 1–2 чужих ядер и PTX/SASS.

## Артефакт

- работающий локальный vLLM-стенд (Qwen2.5-1.5B, запасные 0.5B/AWQ) и настроенный облачный
  OpenAI-совместимый API в `.env`;
- `worklog.md`: VRAM-бюджет, prefix caching/kv-cache-dtype/батчинг, TTFT и tok/s, сравнение
  локально/облако, WMMA vs cuBLAS, решение по облачной аренде;
- разборы чужих ядер и PTX/SASS в `notes.md`;
- рабочий WMMA-пример в `exercises/wmma-gemm/`.

## Чек-лист самопроверки

- [ ] Считаю KV-кэш на токен по конфигу модели и объясняю, влезет ли модель + NER в 6 ГБ
- [ ] Поднимаю vLLM с нужными флагами (`gpu_memory_utilization`, `max_model_len`,
      `enable-prefix-caching`, `kv-cache-dtype`) и объясняю каждый
- [ ] Объясняю, как prefix caching меняет TTFT и метрики кэша, показываю на своих цифрах
- [ ] Различаю prefill (compute-bound) и decode (memory-bound) на цифрах M5/M6
- [ ] Сформулирую критерии «своё ядро vs библиотека» и обосную каждую
- [ ] Разобрал чужое ядро и пересказываю его устройство без исходника
- [ ] WMMA-пример работает на моём GPU, замер против cuBLAS записан
- [ ] Объясняю, зачем TMA и clusters нужны GEMM/attention pipeline на Hopper
- [ ] Переключаю бэкенд LLM (локальный vLLM ↔ облако) через `.env` без правки кода

## Материалы

- vLLM docs: https://docs.vllm.ai/
- OpenAI-compatible API: https://platform.openai.com/docs/api-reference
- CCCL (Thrust + CUB): https://github.com/NVIDIA/cccl
- CUTLASS: https://github.com/NVIDIA/cutlass
- Programming Guide — WMMA section: https://docs.nvidia.com/cuda/cuda-programming-guide/
- PTX ISA (TMA, mbarrier): https://docs.nvidia.com/cuda/parallel-thread-execution/
- Nsight Compute: https://docs.nvidia.com/nsight-compute/
- GPU MODE лекции (CUTLASS, TMA, attention): https://github.com/gpu-mode/lectures
- Deep-ML (доп. задачи по M6): [подборка](../deep-ml.md#m6--vllm-инференс-и-экосистема)

## Повторное прохождение

Повторить эксперимент prefix caching на новом промпте/нагрузке и сверить метрики с pass1;
пересказать письменно конспект Hopper-архитектуры (15 минут, без подглядывания) и сверить
с оригиналом.
