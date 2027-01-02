# M2. Окружение CUDA — теория

**Требует:** M0 — C++ (`&`, `*`, типы, `printf`, CMake, несколько файлов), `theory.md` M0
части I–III; M1 — установленный PyTorch, работающий на GPU через драйвер.
**Даёт для:** M3 — `nvcc`, свойства GPU (потоки/блок, shared memory, SM), `CUDA_CHECK`;
M4 — лимиты shared memory и occupancy; M5 — число SM и bandwidth; M6 — версии CUDA/Toolkit
для vLLM; M7–M8 — память GPU для NER и расширений.

## Карта «тема → раздел → упражнение»

| Тема | Раздел | Упражнение |
|---|---|---|
| драйвер, toolkit, `nvcc` | §1 | установка |
| первая `.cu`-программа, `cudaError_t` | §2 | `hello-cuda` |
| свойства GPU (`cudaDeviceProp`) | §3 | `device-query` |
| CMake для CUDA | §4 | `device-query` |

## §1. Драйвер и CUDA Toolkit

- **Драйвер NVIDIA** — часть системы, общается с GPU; ставится пакетом ОС/драйвером NVIDIA.
  Проверка: `nvidia-smi`.
- **CUDA Toolkit** — компилятор `nvcc`, заголовки (`cuda_runtime.h`), библиотеки
  (`libcudart`), профилировщики (`ncu`, `nsys`), sanitizer. Проверка: `nvcc -V`.
- PyTorch из M1 приносит свой CUDA runtime внутри wheel и работает через драйвер — ему
  Toolkit не обязателен. Toolkit нужен, когда **сами** компилируем `.cu`, считаем через
  `nvcc` и позже собираем расширения.
- Версии: драйвер должен поддерживать Toolkit; PyTorch/transformers/vLLM — быть совместимы
  с версией CUDA (проверяем при установке vLLM в M6).

## §2. Первая `.cu`-программа и `cudaError_t`

`.cu` — C++, который компилирует `nvcc`; пока нет `__global__`-ядер, это обычный C++ с
вызовами CUDA API.

```cpp
#include <cstdio>
#include <cuda_runtime.h>

int main() {
    int count = 0;
    cudaError_t err = cudaGetDeviceCount(&count);
    if (err != cudaSuccess) {
        printf("CUDA error: %s\n", cudaGetErrorString(err));
        return 1;
    }
    printf("CUDA devices: %d\n", count);
    return 0;
}
```

- `cudaGetDeviceCount(&count)` **не возвращает число**: число пишется по адресу (`&count` —
  то же, что в M0 этап 2), а возврат — код статуса `cudaError_t`.
- `cudaSuccess` — успех; иначе `cudaGetErrorString(err)` даёт текст ошибки.
- **Проверять каждый CUDA-вызов** — привычка, без неё ошибки тихо ломают результат.
  В M3 оформим её макросом `CUDA_CHECK` (по образцу `CHECK` из M0 этап 3).

## §3. Свойства GPU: `cudaDeviceProp`

```cpp
cudaDeviceProp prop;
cudaError_t err = cudaGetDeviceProperties(&prop, 0); // 0 — номер устройства
```

Структура-«паспорт» устройства. Ключевые поля:

| Поле | Смысл | Как пригодится |
|---|---|---|
| `name` | имя GPU | инвентаризация |
| `major`, `minor` | compute capability (`8.6` = sm_86, Ampere) | какие фичи доступны (WMMA, FP16) |
| `multiProcessorCount` | число SM | планирование сетки блоков (M3–M5) |
| `totalGlobalMem` | VRAM в байтах (5.67 GiB у 3060 Laptop) | бюджет задач и KV-кэша (M6) |
| `maxThreadsPerBlock` | максимум потоков в блоке (1024) | конфигурация запуска (M3) |
| `maxThreadsPerMultiProcessor` | максимум потоков на SM (1536) | occupancy (M4) |
| `sharedMemPerBlock` | shared memory на блок (48 КБ) | tiling/reduction (M4) |
| `warpSize` | 32 | warp-примитивы (M3–M4) |

`sizes`: `totalGlobalMem` — `size_t` (`%zu`), для ГБ дели на `1024.0*1024.0*1024.0` и печатай
`%.2f`. Не путай `nvidia-smi` (6144 MiB «наклейка») и `totalGlobalMem` (доступно CUDA ~5.67 GiB):
часть памяти забирает драйвер/дисплей.

## §4. CMake для CUDA

```cmake
cmake_minimum_required(VERSION 3.24)
project(device-query LANGUAGES CXX CUDA)
find_package(CUDAToolkit REQUIRED)
add_executable(device-query device-query.cu)
target_link_libraries(device-query PRIVATE CUDA::cudart)
```

- `LANGUAGES CXX CUDA` включает поддержку `.cu` (CMake найдёт `nvcc`);
- `find_package(CUDAToolkit REQUIRED)` создаёт цели вроде `CUDA::cudart`;
- `target_link_libraries(... CUDA::cudart)` линкует runtime CUDA (без него будут
  `undefined reference` на `cuda*`-функции — та же линковка, что в M0 этап 3).

Сборка: `cmake -B build && cmake --build build && ./build/device-query`.

## Мост дальше

- В M3 та же структура `cudaDeviceProp` объяснит, сколько потоков/блоков можно запускать, а
  `inv` из `worklog.md` станет базой для `ncu` и bandwidth.
- В M6 VRAM из `totalGlobalMem` = 5.67 GiB — это тот бюджет, в который должны влезть
  локальная NER-модель и vLLM (Qwen 1.5B + KV-кэш).
- Привычка проверять `cudaError_t` из §2 перерастёт в `CUDA_CHECK` в M3.
