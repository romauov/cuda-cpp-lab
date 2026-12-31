# Этап 3 — абстракции и сборка: микро-задачи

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
от ошибки компиляции, и почему в ней «искажённое» имя функции (name mangling; подробно — в M6).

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

## 4. `template_func.cpp` — шаблон функции

```cpp
template <typename T>
T max_of(T a, T b) { return a > b ? a : b; }
```

Вызови для `int` и `double`, выведи результат. Затем раскомментируй
`max_of(1, 2.5)` — прочитай ошибку и почини **двумя способами**:
- явно указать тип: `max_of<double>(1, 2.5)`;
- добавить второй параметр шаблона `template <typename T, typename U>` и выбрать общий тип
  (или просто привести `static_cast<double>(1)`).

Затем `auto r = max_of(3, 4);` — ответь, какой тип у `r`.

## 5. `template_fixed.cpp` — шаблон класса и параметр-значение

Напиши:

```cpp
template <typename T, int N>
struct FixedArray {
    static_assert(N > 0, "N must be positive");
    T data[N];
    T& operator[](int i) { return data[i]; }
    const T& operator[](int i) const { return data[i]; }
    int size() const { return N; }
};
```

Используй `FixedArray<int, 4>` и `FixedArray<double, 3>`, заполни и напечатай.
Затем раскомментируй `FixedArray<int, 0> bad;` — прочитай ошибку `static_assert`.

Ответь в `notes.md`: что означает `template <int N>` и почему `template <int BLOCK_SIZE>`
пригодится в CUDA-ядре (M4–M5) — размер блока становится известен компилятору.

## 6. `lambdas.cpp` — лямбды и алгоритмы

Дан `std::vector<int> v{3, 1, 4, 1, 5, 9, 2, 6};`.

1. Отсортируй `v` по убыванию своей лямбдой (`std::sort`, `#include <algorithm>`).
2. Посчитай количество чётных через `std::count_if` (лямбда `[](int x) { return x % 2 == 0; }`).
3. Посчитай сумму через `std::for_each` с лямбдой, захватывающей `sum` по ссылке `[&sum]`.
4. Заведи `int threshold = 5;` и лямбду `[threshold](int x) { return x > threshold; }`;
   внутри main измени `threshold = 2;` — объясни, почему лямбда продолжила сравнивать с 5.
5. Попробуй изменить `threshold` внутри лямбды с `mutable` — объясни, почему снаружи
   значение не изменилось.

## 7. Итоговый проект — `Matrix`

См. `../matrix-project/README.md`. Сдаётся после задач 1–6.

## Контрольный лист этапа 3

- [ ] Собираю проект из `.h` + `.cpp` вручную и через CMake (библиотека + executable)
- [ ] Отличу ошибку компиляции от `undefined reference`
- [ ] Пишу шаблон функции и класса, включая `template <typename T, int N>` и `static_assert`
- [ ] Знаю, что ловит `[&]` и `[=]` в лямбде
- [ ] Написал макрос `CHECK` и понимаю, зачем он макрос
- [ ] Сделал проект `Matrix` (см. `../matrix-project/README.md`)
