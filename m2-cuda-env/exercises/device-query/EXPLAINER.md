# Разбор: device-query — паспорт железа + CMake (M2, шаг 2б)

> Учебный материал. Читается **до** выполнения задания из `README.md`.

## Сначала — какую задачу решаем

К концу упражнения у нас в `worklog.md` должна лежать **инвентаризация железа**:
таблица свойств GPU, к которой мы будем возвращаться весь курс:

- compute capability (8.6) → какие фичи доступны (WMMA, FP8-эксперименты в M8);
- число SM → сколько блоков реально влезет параллельно;
- объём памяти (6 ГБ) → границы размеров задачи;
- лимиты потоков/блок и shared memory → на них мы упрёмся в M4;
- пиковая bandwidth (посчитаем в M3) → процент от неё в каждом ворклоге.

И заодно вводим CMake — стандартный способ сборки C++/CUDA-проектов.

## Что нужно знать про `cudaDeviceProp`

Это структура (набор полей). Заполняется вызовом:

```cpp
cudaDeviceProp prop;
cudaError_t err = cudaGetDeviceProperties(&prop, deviceIndex);
```

- `&prop` — адрес структуры: функция заполнит её (out-параметр);
- `deviceIndex` — номер устройства (`0`, если оно одно);
- возврат — статус `cudaError_t` (тот же ритуал проверки `check`).

Нужные нам поля (в скобках — как печатать):

| Поле | Смысл | Тип/печать |
|---|---|---|
| `name` | имя устройства | `char[]` → `%s` |
| `major`, `minor` | compute capability (major.minor) | `int` → `%d` |
| `multiProcessorCount` | число SM | `int` → `%d` |
| `totalGlobalMem` | память, **в байтах** — переведи в ГБ: `prop.totalGlobalMem / (1024.0*1024.0*1024.0)` | `size_t` → считать через `double`, печать `%.2f` |
| `maxThreadsPerBlock` | максимум потоков в блоке | `int` → `%d` |
| `maxThreadsPerMultiProcessor` | максимум потоков на SM | `int` → `%d` |
| `sharedMemPerBlock` | shared memory на блок, байты | `size_t` → `%zu` |
| `warpSize` (по желанию) | размер warp'а | `int` → `%d` |
| `l2CacheSize` (по желанию) | кэш L2 | `int` → `%d` |

Обрати внимание на **типы**: у `totalGlobalMem` и `sharedMemPerBlock` тип `size_t`, не `int`.
Если напечатать `size_t` через `%d` — получишь мусор/предупреждение; для `size_t` — `%zu`.
Для перевода памяти в ГБ мы делаем `double`-деление и печатаем `%.2f`.

## Что нужно знать про CMake

### Задача CMake

Без CMake сборка выглядит так: вручную пишешь длинную команду `nvcc hello.cu -o hello`
(а в большом проекте — много файлов, флаги, пути к библиотекам). CMake — **генератор
систем сборки**: ты описываешь проект один раз в `CMakeLists.txt`, а он сам создаёт файлы
сборки (Makefile/Ninja/…) для твоей машины.

Два шага:

```bash
cmake -B build          # «настроить»: прочитать CMakeLists, создать build/ с файлами сборки
cmake --build build      # «собрать»: вызвать сгенерированную сборку → бинарник в build/
```

`-B build` = «каталог сборки — `build/`»; свои сгенерированные файлы он кладёт туда,
исходники не трогает. Бинарник получится `build/device-query`.

### Минимальный `CMakeLists.txt` с разбором

```cmake
cmake_minimum_required(VERSION 3.24)

project(device-query LANGUAGES CXX CUDA)

find_package(CUDAToolkit REQUIRED)

add_executable(device-query device-query.cu)

target_link_libraries(device-query PRIVATE CUDA::cudart)
```

Строка за строкой:

- **`cmake_minimum_required(VERSION 3.24)`** — минимальная версия CMake, синтаксис которой
  мы используем (у тебя 3.28.3 — подходит).
- **`project(device-query LANGUAGES CXX CUDA)`** — имя проекта и языки. Слово `CUDA` включает
  поддержку CUDA: CMake сам найдёт `nvcc` и научится собирать `.cu`. (`CXX` — C++ для общих файлов.)
- **`find_package(CUDAToolkit REQUIRED)`** — найти установленный CUDA Toolkit и создать
  готовые цели вроде `CUDA::cudart` (runtime-библиотека, где `cudaGetDeviceProperties`).
  `REQUIRED` = «если не найду — ошибка, не продолжать». CMake ищет Toolkit в стандартных
  местах — у нас `/usr/local/cuda`.
- **`add_executable(device-query device-query.cu)`** — цель: исполняемый файл с именем
  `device-query` из исходника `device-query.cu`. CMake увидит `.cu` и пошлёт файл в `nvcc`.
- **`target_link_libraries(device-query PRIVATE CUDA::cudart)`** — прилинковать к цели
  `device-query` библиотеку `CUDA::cudart`. Без неё будут undefined reference'ы на
  `cudaGetDeviceProperties` и др. `PRIVATE` = библиотека нужна только самой цели,
  не тем, кто её использует (для приложения это и правильно).

Сборка и запуск:

```bash
cmake -B build
cmake --build build
./build/device-query
```

### Мини-словарь CMake

- **target** (цель) — то, что CMake собирает: `add_executable` / `add_library`.
- **свойство/подключение** — через `target_*`-команды (`target_link_libraries`, `target_include_directories`, `target_compile_options`). Никаких глобальных `include_directories` — только «через цель».
- **цели с `::`** — готовые из `find_package`: `CUDA::cudart`, `CUDA::cuda_driver`…

## Задание (после разбора)

Сделай в `m2-cuda-env/exercises/device-query/`:

1. `device-query.cu`:
   - `cudaGetDeviceCount` → цикл по устройствам → `cudaGetDeviceProperties(&prop, i)`;
   - печать: `name`, `major.minor`, `multiProcessorCount`, `totalGlobalMem` в ГБ (`%.2f`),
     `maxThreadsPerBlock`, `maxThreadsPerMultiProcessor`, `sharedMemPerBlock`;
   - **все CUDA-вызовы — через `check`** (проверка из hello-cuda остаётся законом).
2. `CMakeLists.txt` — по образцу выше (имя цели — `device-query`).
3. Собери, проверь чистую пересборку: `rm -rf build && cmake -B build && cmake --build build`.
4. Запусти и **сохрани вывод в `worklog.md`** как «Инвентаризация железа (дата)».

Ожидаемо увидишь (проверь, что сходится с реальностью):
- `8.6` compute capability;
- 30 SM (у RTX 3060 Laptop 6 ГБ — 30 SM);
- ~6.0 ГБ памяти;
- `maxThreadsPerBlock` = 1024;
- `maxThreadsPerMultiProcessor` = 1536;
- `sharedMemPerBlock` = 49152 (48 КБ);
- `warpSize` = 32.

## Вопросы «на потом» (не отвечать сейчас — вернуться в M4/M5)

- Что означает `sharedMemPerBlock = 49152` и почему для M4 это ключевое число?
  *(ответ придёт в M4, когда будем упираться в shared memory)*
- Что такое SM и как число SM свяжется с конфигурацией запуска в M5?
  *(ответ придёт в M5, на планировании блоков GEMM)*
