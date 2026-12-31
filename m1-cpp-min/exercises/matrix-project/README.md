# Итоговый проект M1 — `Matrix` с CMake

Небольшой, но полный проект: класс с данными в `std::vector`, методы, сборка из нескольких
файлов через CMake (библиотека + executable), Debug и Release.

## Структура

```
matrix-project/
  CMakeLists.txt
  matrix.h
  matrix.cpp
  main.cpp
```

## Что написать

### `matrix.h`

```cpp
#pragma once
#include <vector>

class Matrix {
public:
    Matrix(int rows, int cols);          // данные обнулить (vector сам заполнит нулями)
    double& operator()(int r, int c);    // доступ на запись
    double operator()(int r, int c) const; // доступ на чтение
    int rows() const;
    int cols() const;
    void fill(double value);             // заполнить все элементы
    void print() const;                  // печать по строкам, числа с %.2f
private:
    int rows_;
    int cols_;
    std::vector<double> data_;           // данные храним здесь (без new/delete)
};

Matrix add(const Matrix& a, const Matrix& b); // поэлементная сумма
```

### `matrix.cpp`

Реализуй методы и `add`. Внутри `operator()` индекс: `r * cols_ + c`.
В `add` проверь `assert(a.rows() == b.rows() && a.cols() == b.cols())`.

### `main.cpp`

- создай матрицы `A(2, 3)` и `B(2, 3)`, заполни (`A.fill(2.0)`, `B.fill(3.0)` или вручную);
- напечатай `A`, `B` и `C = add(A, B)`;
- проверь `assert(C(0, 2) == 5.0)`.

### `CMakeLists.txt`

- `cmake_minimum_required(VERSION 3.16)`, `project(matrix LANGUAGES CXX)`;
- стандарт C++17;
- `add_library(matrix STATIC matrix.cpp)`, `target_include_directories(matrix PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR})`, `target_compile_options(matrix PRIVATE -Wall -Wextra)`;
- `add_executable(test_matrix main.cpp)`, `target_link_libraries(test_matrix PRIVATE matrix)`,
  `target_compile_options(test_matrix PRIVATE -Wall -Wextra)`.

Собери:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/test_matrix

cmake -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
./build-release/test_matrix
```

## Критерии сдачи

- [ ] Собирается с нуля (`rm -rf build build-release` → снова две команды cmake)
- [ ] Нет предупреждений компилятора при `-Wall -Wextra`
- [ ] `main` печатает обе матрицы и сумму, `assert` проходит
- [ ] В `notes.md` одной фразой: что изменилось в `Matrix` само бы, если бы мы копировали
      матрицу (`std::vector` внутри уже умеет копировать — вот почему свой деструктор не нужен)
- [ ] В `notes.md`: зачем нужны два каталога `build` и `build-release`

## На потом (перед M6)

После первых CUDA-ядер и PyTorch-расширений вернёмся к этому классу и добавим move-семантику
и правило пяти — осознанно, а не «потому что в учебнике». Сейчас достаточно копирования по
умолчанию (его делает `std::vector`).
