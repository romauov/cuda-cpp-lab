# Этап 3 — сборка, линковка и макросы: микро-задачи

**Сначала теория:** [`../../theory.md`](../../theory.md), часть III (§1–§4).
Задачи идут по порядку. Отдельная папка на задачу, если в задаче несколько файлов.
Сборка:

```bash
g++ -std=c++17 -Wall -Wextra имя.cpp -o /tmp/имя && /tmp/имя
```

## 1. `multi/` — несколько файлов, линковка

Создай в папке `multi/` три файла:

- `math_utils.h` — `#pragma once`, объявления `int add(int a, int b);` и `int mul(int a, int b);`;
- `math_utils.cpp` — определения этих функций;
- `main.cpp` — вызывает `add(2, 3)` и `mul(4, 5)`, печатает результаты.

Собери вручную:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp math_utils.cpp -o /tmp/app && /tmp/app
```

Теперь убери `math_utils.cpp` из команды и собери снова. Прочитай ошибку линкера
(`undefined reference to add(int, int)`) и запиши в `notes.md`: чем эта ошибка отличается
от ошибки компиляции, и почему в ней «искажённое» имя функции (name mangling; подробно — в M8).

## 2. `multi/CMakeLists.txt` — CMake: библиотека + executable

В той же папке `multi/` напиши `CMakeLists.txt`:

- `cmake_minimum_required(VERSION 3.16)`, `project(cpp_multi LANGUAGES CXX)`;
- `set(CMAKE_CXX_STANDARD 17)`, `set(CMAKE_CXX_STANDARD_REQUIRED ON)`;
- `add_library(math_utils STATIC math_utils.cpp)`;
- `target_include_directories(math_utils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})`;
- `target_compile_options(math_utils PRIVATE -Wall -Wextra)`;
- `add_executable(app main.cpp)`, `target_link_libraries(app PRIVATE math_utils)`,
  `target_compile_options(app PRIVATE -Wall -Wextra)`.

Собери в Debug и Release:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/app

cmake -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
./build-release/app
```

Найди разницу флагов (`-g` vs `-O3` или `-O2`) в `build/CMakeFiles/app.dir/flags.make`
или в `build-release/CMakeFiles/app.dir/flags.make` и запиши в `notes.md`.

## 3. `macros.cpp` — препроцессор и макросы

1. Определи `#define SQUARE(x) ((x) * (x))`. Выведи `SQUARE(2 + 3)` и объясни,
   зачем нужны внешние скобки (попробуй без них, увидишь `2 + 3 * 2 + 3`).
2. Определи макрос `CHECK(expr, msg)`, который при ложном `expr` печатает
   `msg`, файл и строку (`__FILE__`, `__LINE__`) и делает `return 1` из функции.
   Используй его в `main` два раза: один раз с истинным условием, один — с ложным.
3. Добавь `#ifdef DEBUG` с печатью отладочного сообщения; собери с `-DDEBUG` и без.
4. Добавь `static_assert(sizeof(int) == 4, "int must be 4 bytes");`.

Ответь в `notes.md`: почему `CHECK` должен быть макросом, а не функцией (подсказка:
`__LINE__` и `return` из **вызывающей** функции); как это связано с `CUDA_CHECK` в M3.

## Контрольный лист этапа 3

- [ ] Собираю проект из `.h` + `.cpp` вручную и через CMake (библиотека + executable)
- [ ] Отличу ошибку компиляции от `undefined reference`
- [ ] Написал макрос `CHECK` и понимаю, зачем он макрос
- [ ] Объясняю `#pragma once`, `#include`, `#ifdef`, `static_assert`
