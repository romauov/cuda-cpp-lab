# M3. CUDA-основы: модель исполнения и первые ядра (3–4 недели, ~25 ч)

> Старт: скопируй `common/templates/notes.md` и `worklog.md` сюда.
> **Сначала теория:** [`theory.md`](theory.md).

**Требует:** M0 (C++: указатели, память, макросы, CMake), M2 (Toolkit/`nvcc`, свойства GPU,
`CUDA_CHECK`-привычка).
**Даёт для:** M4 (coalescing/shared/редукции), M5 (GEMM), M6 (vLLM и профилировщики),
M8 (свои ML-ядра и расширение).

## Цель модуля

Писать **корректные** ядра и понимать, во что разворачивается запуск на железе.
Это модуль про правильность и ментальную модель, не про скорость (скорость — M4–M5).

## Программа

### Неделя 1 — модель исполнения и первый kernel

- Программная модель: host/device, kernel launch, grid → block → thread → warp;
- квалификаторы CUDA C++: `__global__`, `__device__`, `__host__`, `__shared__`,
  `__constant__`, `__managed__`, `__restrict__`, `__launch_bounds__` (пока — что означает
  каждый; `__restrict__` и `__launch_bounds__` глубже в M4–M5);
- типы и переменные: `dim3`, `float2`/`float4`, `size_t`, встроенные `threadIdx`/`blockIdx`/
  `blockDim`/`gridDim`, `warpSize`;
- индексация: `blockIdx`, `threadIdx`, `blockDim`, `gridDim` — рисовать схему каждой конфигурации;
- `cudaMalloc/Free`, `cudaMemcpy` (и что H2D/D2H копирование — самая дорогая часть тривиальных задач);
- обработка ошибок: свой макрос `CUDA_CHECK` (запуск без проверки ошибок — главный антипаттерн новичка);
- `exercises/vector-add/` — с проверкой корректности против CPU-версии.

### Неделя 2 — 2D-индексация и divergence

- `saxpy` и `matrix add` с 2D-конфигурацией (block 16×16);
- граница массива: `if (row < N && col < N)` — и что происходит с warp'ами у границы;
- divergence: ветвления внутри warp, почему это больно и когда не больно;
- `exercises/transpose-naive/` — наивный transpose (его оптимизируем в M4 — станет эталоном «до»);
- пробуем разные конфигурации запуска (block size 32/128/256/1024) — времена в `worklog.md`.

### Неделя 3 — замеры и профайлер

- Замер времени: `cudaEvent` (elapsed time между событиями) vs часы хоста — почему второе врёт;
- асинхронность: потоки (`cudaStream_t`), `cudaMemcpyAsync`, синхронизация stream/event —
  зачем нужен stream и почему без синхронизации замер врёт;
- харнесс в `common/bench/` (см. `common/README.md`): прогрев + N повторов + медиана;
- Nsight Systems (`nsys`): первый трейс — что видно (запуски ядер, копирования, зазоры);
- Nsight Compute (`ncu`): первый отчёт по kernel — где смотреть время, память, occupancy;
- `exercises/bandwidth-copy/`: замер пиковой bandwidth копирования: `cudaMemcpy` vs
  copy-kernel — % от теоретического пика карты запиши, это база для всех будущих сравнений.

### Неделя 4 — мини-проект

- `exercises/grayscale/`: RGB→grayscale и threshold по 2D-данным (без IO — просто массивы,
  генерируются в коде);
- **многофайловая сборка:** вынести ядро и `__device__`-функции в отдельный `.cu`/`.h`,
  собрать CMake-цель из нескольких файлов (при необходимости — separable compilation,
  `CUDA_RESOLVE_DEVICE_SYMBOLS`);
- всё по канону: CUDA_CHECK, проверка корректности, харнесс, отчёт ncu, ворклог.

## Артефакт

- `worklog.md`: бенчмарки vector add / saxpy / transpose, % пиковой bandwidth,
  сравнение конфигураций запуска с выводами;
- все ядра проходят проверку корректности и чисты по `compute-sanitizer --memcheck`.

## Чек-лист самопроверки

- [ ] Могу нарисовать grid/block/thread для любой размерности задачи и написать индексацию без ошибок
- [ ] Объясняю warp, SIMT и divergence на своём примере (где ветка дешёвая, где дорогая)
- [ ] Каждое моё ядро проверяет ошибки и я могу показать, как находил out-of-bounds через sanitizer
- [ ] Знаю разницу между замером через events и через часы хоста
- [ ] Называю пиковую bandwidth своего GPU и сколько % выжимает мой copy-kernel
- [ ] Объясняю назначение квалификаторов `__global__`/`__device__`/`__host__`/`__shared__`/`__restrict__`
- [ ] Собираю CUDA-проект из нескольких `.cu`/`.h` через CMake

## Материалы

- Programming Guide, главы 1–3 (модель, память, запуск): https://docs.nvidia.com/cuda/cuda-programming-guide/
- «Even Easier Introduction to CUDA» (Mark Harris): https://developer.nvidia.com/blog/even-easier-introduction-cuda/
- cuda-samples → `Samples/` (vectorAdd как эталон для сравнения стиля)
- Nsight Compute docs: https://docs.nvidia.com/nsight-compute/
- Nsight Systems docs: https://docs.nvidia.com/nsight-systems/
- PMPP, главы 2–4 (точечно)
- Deep-ML (доп. задачи по M3): [подборка](../deep-ml.md#m3--cuda-основы)

## Повторное прохождение

Переписать vector add и transpose с нуля без подглядывания; сравнить с pass1 —
сколько минут занимает рабочий цикл (должно заметно ускориться).
