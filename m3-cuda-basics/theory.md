# M3. CUDA-основы — теория

**Требует:** M0 — указатели, `new/delete`, `struct`, CMake, макрос `CHECK` (`theory.md` M0,
части II–III); M2 — Toolkit/`nvcc`, `cudaError_t`, `cudaDeviceProp`, инвентаризация железа.
**Даёт для:** M4 — иерархия памяти, coalescing, shared, редукции; M5 — tiling и roofline;
M6 — понимание prefill/decode и метрик vLLM; M8 — своё ядро в PyTorch-расширении.

## Карта «тема → раздел → упражнение»

| Тема | Раздел | Упражнение |
|---|---|---|
| host/device, kernel, grid/block/thread | §1 | `vector-add` |
| индексация и границы | §2 | `vector-add`, `saxpy` |
| память GPU: `cudaMalloc`/`cudaMemcpy` | §3 | `vector-add` |
| `CUDA_CHECK` | §4 | все упражнения |
| 2D-индексация, divergence | §5 | `transpose-naive`, `matrix-add` |
| замеры: events, потоки, синхронизация | §6 | замеры конфигураций |
| `nsys`/`ncu`, bandwidth | §7 | `bandwidth-copy` |
| мини-проект и многофайловая сборка | §8 | `grayscale` |

## §1. Модель исполнения

CUDA-программа запускается как обычная: `main` на **host** (CPU) командует **device** (GPU).

- **kernel** — функция, выполняемая на GPU, объявляется `__global__`:
  `__global__ void add(int* c, const int* a, const int* b, int n)`.
- Запуск: `add<<<grid, block>>>(c, a, b, n);` — конфигурация в угловых скобках.
- **thread** — один поток; **block** — группа потоков (до 1024), у блока общая shared-память
  и барьер; **grid** — все блоки запуска.
- Встроенные переменные: `threadIdx`, `blockIdx` (`dim3`), `blockDim`, `gridDim`.
- Глобальный индекс потока:

```cpp
int i = blockIdx.x * blockDim.x + threadIdx.x;
if (i < n) c[i] = a[i] + b[i];   // граница обязательна
```

- Число блоков: `int blocks = (n + blockSize - 1) / blockSize;` (округление вверх).
- **warp** — 32 потока, выполняющихся вместе (SIMT). Потоки warp'а идут по одной инструкции;
  разное ветвление внутри warp'а — **divergence** (§5).
- `__device__` — функция, вызываемая только с GPU; `__host__` — только с CPU; `__host__
  __device__` — обе; `__shared__` — переменная в shared-память блока; `__constant__` — в
  константную память; `__restrict__` — обещание компилятору, что указатели не алиасятся.

Поток — это «одна единица работы»; в отличие от CPU-цикла каждый поток знает свой номер и
выполняет свою часть массива.

## §2. Индексация и границы

- Для 1D массива длины `n`: `i = blockIdx.x * blockDim.x + threadIdx.x`; поток с `i < n`
  обрабатывает элемент `i`, остальные выходят.
- **Проверка границы** (`if (i < n)`) обязательна: потоков может быть больше, чем элементов.
  Без неё — запись за пределы массива, порча памяти, падение.
- Часто пишут grid-stride loop для любого размера:

```cpp
for (int i = blockIdx.x * blockDim.x + threadIdx.x; i < n; i += blockDim.x * gridDim.x)
    c[i] = a[i] + b[i];
```

- Индексы и размеры — `size_t`/`int`; помни, что `blockIdx.x * blockDim.x` может быть
  больше `int` на огромных массивах — в нашем курсе размеры скромные, но тип `size_t` полезен.

## §3. Память GPU: `cudaMalloc`, `cudaMemcpy`, `cudaFree`

Память GPU отдельна от памяти CPU (в M0 ты работал с `new`/`delete` — здесь та же идея,
но для device):

```cpp
int *d_a = nullptr;
cudaMalloc(&d_a, n * sizeof(int));            // выделить n int на GPU (адрес пишется в d_a)
cudaMemcpy(d_a, h_a, n * sizeof(int), cudaMemcpyHostToDevice); // H2D
kernel<<<blocks, threads>>>(d_a);
cudaMemcpy(h_a, d_a, n * sizeof(int), cudaMemcpyDeviceToHost); // D2H
cudaFree(d_a);
```

- `cudaMalloc` возвращает `cudaError_t`, а указатель пишет по адресу `&d_a` — тот же приём
  out-параметра из M2 (`cudaGetDeviceCount(&count)`).
- H2D/D2H копирование — дорогое; в тривиальных задачах оно часто занимает больше времени,
  чем само ядро. В M6 (vLLM/сервис) это же разделение «данные на GPU / команды с CPU»
  проявится в стриминге и TTFT.
- После ядра перед чтением результата на CPU `cudaMemcpy` синхронен (для default stream);
  про потоки — §6.
- `cudaFree(nullptr)` безопасен; утечка памяти GPU — ошибка, как `new` без `delete` в M0.

## §4. Обработка ошибок: `CUDA_CHECK`

Код запуска ядра сам ошибок не возвращает (запуск асинхронный), ошибки приходят через
возврат CUDA API. Привычка из M2 — проверять каждый вызов. Макрос из M0 этапа 3 превращается в:

```cpp
#define CUDA_CHECK(call)                                                      \
    do {                                                                      \
        cudaError_t err = (call);                                             \
        if (err != cudaSuccess) {                                             \
            fprintf(stderr, "CUDA error at %s:%d: %s\n",                      \
                    __FILE__, __LINE__, cudaGetErrorString(err));             \
            exit(1);                                                          \
        }                                                                     \
    } while (0)

CUDA_CHECK(cudaMalloc(&d_a, n * sizeof(int)));
```

- `__FILE__`/`__LINE__` показывают место, как `CHECK` из M0.
- После запуска ядра: `CUDA_CHECK(cudaGetLastError());` ловит ошибку конфигурации запуска;
  `CUDA_CHECK(cudaDeviceSynchronize());` — дождаться и увидеть ошибки выполнения ядра
  (для отладки; в замерах синхронизация — часть замера).
- `compute-sanitizer --memcheck ./app` ловит выход за границы и некорректные обращения.

## §5. 2D-индексация и divergence

Для матрицы `rows × cols` удобна 2D-сетка:

```cpp
dim3 block(16, 16);
dim3 grid((cols + block.x - 1) / block.x, (rows + block.y - 1) / block.y);
// внутри ядра:
int col = blockIdx.x * blockDim.x + threadIdx.x;
int row = blockIdx.y * blockDim.y + threadIdx.y;
if (row < rows && col < cols) { ... }
```

- Адрес элемента: `row * cols + col` — строки подряд (row-major), как `vector` в M0.
- **Divergence:** потоки одного warp'а (32 шт.) выполняют одну инструкцию; если условие
  разводит их по разным ветвям, ветви исполняются последовательно с маскированием. Для
  границы `if (row < rows && col < cols)` расход невелик; для больших разных ветвей внутри
  warp'а — может быть дорого. В M4 увидим, как это влияет на transpose/reduction.
- `transpose-naive`: читаем `A[row][col]`, пишем `B[col][row]`; наивный доступ к одному
  измерению не coalesced — в M4 починим shared-памятью.

## §6. Время: `cudaEvent`, потоки, синхронизация

- Часы хоста (`chrono`) меряют CPU-время и не видят асинхронный GPU: запуск ядра лишь
  ставит задачу в очередь. Нужны **CUDA events**:

```cpp
cudaEvent_t start, stop;
cudaEventCreate(&start);
cudaEventCreate(&stop);
cudaEventRecord(start);
for (int i = 0; i < N; ++i) kernel<<<grid, block>>>(...);
cudaEventRecord(stop);
cudaEventSynchronize(stop);
float ms = 0.0f;
cudaEventElapsedTime(&ms, start, stop);
```

- `cudaEventSynchronize(stop)` ждёт завершения; без него время будет неполным.
- **Поток (stream)** — очередь операций на GPU: `cudaStream_t s; cudaStreamCreate(&s);`
  ядро `<<<grid, block, 0, s>>>`, асинхронная копия `cudaMemcpyAsync(..., s)`.
  Разные потоки могут перекрывать копирование и вычисления; синхронизация —
  `cudaStreamSynchronize(s)`/события. Замер без учёта потока/синхронизации врёт.
- Харнесс в `common/bench/`: прогрев → N повторов → медиана; фиксируй конфигурацию
  запуска в выводе, чтобы цифры можно было воспроизвести.

## §7. `nsys`, `ncu` и bandwidth

- **Nsight Systems (`nsys`)** — таймлайн: когда стартовали ядра, копирования, промежутки.
  `nsys profile -o trace ./app` → открыть в Nsight Systems.
- **Nsight Compute (`ncu`)** — детальный отчёт по одному ядру: длительность, memory chart,
  SOL (speed of light), occupancy, stall reasons. `ncu --set full ./app` (или `--kernel-name`).
- **Bandwidth** — сколько байт в секунду прочитано/записано. Для копии `n` `float`:
  трафик ≈ `2 · n · 4` байт (чтение + запись); `GB/s = байты / время`.
- `bandwidth-copy`: `cudaMemcpy` D2D vs свой copy-kernel, сравнение с теоретическим пиком
  из спецификации/`ncu` — получаешь базу «% от пиковой bandwidth» для M4–M5.
- Размеры и конфигурации (block 32/128/256/512/1024) меняй по одной переменной, записывай
  в `worklog.md`: что мерил → чем → числа → вывод.

## §8. Мини-проект и сборка `.cu` из нескольких файлов

- `grayscale`: RGB→gray и threshold по 2D-массиву; использовать 2D-сетку, `CUDA_CHECK`,
  проверку корректности против CPU-версии, замер и отчёт `ncu`.
- Несколько `.cu`/`.h`: объявления ядер в `.h`, реализации в `.cu`, сборка CMake-целью из
  нескольких файлов. Для вызова `__device__`-функций из другого `.cu` может понадобиться
  separable compilation (`CUDA_RESOLVE_DEVICE_SYMBOLS` / `CMAKE_CUDA_SEPARABLE_COMPILATION ON`).
- Всё по канону: корректность → `compute-sanitizer --memcheck` → замер → `worklog.md`.

## Мост дальше

- M4: тот же `bandwidth` и индексация станут инструментом оптимизации coalescing/shared.
- M5: grid/block и измерения превратятся в лестницу GEMM и roofline.
- M6: поймёшь, почему LLM-инференс упирается в память: decode похож на memory-bound
  copy-ядро, prefill — на compute-bound GEMM.
- M8: своё ядро будет собрано как PyTorch-расширение и проверено `ncu`/сравнением с torch.
