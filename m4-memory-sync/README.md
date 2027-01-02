# M4. Память и синхронизация (3 недели, ~20 ч)

> Старт: скопируй `common/templates/notes.md` и `worklog.md` сюда.
> **Сначала теория:** [`theory.md`](theory.md).

**Требует:** M3 (ядра, индексация, память GPU, замеры events, `ncu`/`nsys`, `CUDA_CHECK`).
**Даёт для:** M5 (tiling GEMM, bandwidth), M6 (понимание KV-кэша/памяти), M7 (NER-инференс
на GPU), M8 (своё ML-ядро и редукции в расширении).

## Цель модуля

Понять, что GPU упирается в память почти всегда, и научиться это видеть и чинить:
coalescing, shared memory, bank conflicts, атомарные операции, warp-примитивы.
После этого модуля «оптимизировать» перестаёт быть словом и становится процедурой.

## Программа

### Неделя 1 — coalescing и shared memory

- Иерархия памяти: регистры → shared → L1/L2 → global; латентности и объёмы (таблица в notes);
- coalescing: `exercises/coalescing/` — суммирование по строкам vs по столбцам матрицы,
  один и тот же объём работы, разница в разы — снять отчёты `ncu`, выписать
  memory-метрики (sectors per request);
- shared memory: tiled transpose (исправляем наивный transpose из M3) — раскладка tile,
  почему с shared и coalesced записью/чтением ускорение;
- bank conflicts: свёрточная память по колонкам shared-массива; как диагностировать (`ncu`)
  и чинить (padding).

### Неделя 2 — редукция и атомарные операции

- Лестница редукции (все версии — отдельные файлы, замеры в ворклог):
  1. наивная (interleaved addressing) →
  2. последовательное сжатие + divergence-ловушка →
  3. shared memory per-block →
  4. warp shuffle (`__shfl_down_sync`) — без shared на финальном уровне;
- атомики: `atomicAdd`, `atomicCAS` и когда он дорог; `__threadfence`/memory fence — зачем;
  `exercises/histogram/` — гистограмма на global-атомиках,
  потом версия с shared-гистограммой per-block (сравнить);
- warp-примитивы: `__shfl_sync`/`__shfl_down_sync`, `__syncwarp`, `__ballot_sync`;
  `volatile` для разделяемых данных — где нужен и почему не заменяет `__syncthreads`;
- `compute-sanitizer --racecheck` — специально сломать редукцию (убрать `__syncthreads`),
  поймать race, починить.

### Неделя 3 — occupancy и сравнение с библиотеками

- Occupancy: что ограничивает (регистры, shared, block size), `__launch_bounds__`,
  `ncu` occupancy-раздел — научиться читать stall reasons;
- ловушка «occupancy ≠ скорость»: показать на своём kernel, где меньшая occupancy быстрее;
- сравнение с CUB: `cub::DeviceReduce` на своих данных — сколько % от него выжимает
  моя лучшая редукция; разбор, что CUB делает иначе (заглянуть в исходники — они читаемые).

## Артефакт

- `worklog.md`: лестница редукции (время, GBps, % пиковой bandwidth на каждой версии),
  transpose наивный vs tiled, гистограмма global vs shared, сравнение с CUB;
- конспект: таблица метрик `ncu`, которые смотришь всегда (SOL, memory chart, occupancy).

## Чек-лист самопроверки

- [ ] Объясняю coalescing с цифрами из своего же `ncu`-отчёта
- [ ] Нахожу bank conflict по коду и чиню padding'ом
- [ ] Пишу warp-shuffle редукцию с нуля, без конспекта
- [ ] Объясняю, зачем `volatile`, `__threadfence` и `atomicCAS`, и чем они отличаются от `__syncthreads`
- [ ] Специально ломаю синхронизацию и ловлю это racecheck'ом
- [ ] Могу объяснить, почему высокий occupancy не гарантирует скорость

## Материалы

- PMPP, главы про память, редукцию, гистограммы (точечно, под тему недели)
- Best Practices Guide: https://docs.nvidia.com/cuda/cuda-c-best-practices-guide/
- Nsight Compute — метрики и stall reasons: https://docs.nvidia.com/nsight-compute/
- CUB (DeviceReduce и др.): https://github.com/NVIDIA/cccl
- Compute Sanitizer: https://docs.nvidia.com/cuda/compute-sanitizer/
- Deep-ML (доп. задачи по M4): [подборка](../deep-ml.md#m4--память-и-синхронизация)

## Повторное прохождение

Написать warp-shuffle редукцию с нуля в `exercises/reduction/pass2/` — тайминг себя:
цель «корректно с первого раза за 30 минут».
