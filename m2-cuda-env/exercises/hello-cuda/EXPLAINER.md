# Разбор: первая CUDA-программа (hello-cuda)

> Учебный материал M2. Читается **до** выполнения задания из `README.md`.
> Здесь всё, что нужно знать, чтобы написать и понять `hello.cu` с нуля.

## 1. Что такое `.cu` и чем он отличается от `.cpp`

Файл `.cu` — обычный C++, который компилирует **nvcc**. Внутри могут быть:

- обычный код (функции, структуры, `main`) — исполняется на **CPU** (host);
- специально помеченный код ядер — исполняется на **GPU** (device).

Пока мы не пишем `__global__`-функций, весь наш `.cu` — это обычная программа на C++,
просто с доступом к библиотеке CUDA (её функции объявлены в `cuda_runtime.h`).

## 2. Зачем вызывать что-то из CUDA в обычной программе

Любая CUDA-программа запускается как обычная: стартует `main` на CPU, а уже из него
мы **командуем GPU** через вызовы вида `cudaGetDeviceCount(...)` — это как вызов
функции-посредника: «спроси у драйвера, сколько там GPU». Ответ приходит обычным
значением или записывается в место, адрес которого мы дали.

## 3. Первый разбор кода (читай строку за строкой)

```cuda
#include <cstdio>           // printf
#include <cuda_runtime.h>   // все CUDA-объявления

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

Что здесь написано:

- `cudaGetDeviceCount(&count)` — функция **не возвращает число устройств**: она возвращает
  **код статуса** (`cudaError_t`), а число записывает по адресу `&count`. Поэтому `&` —
  обязательно: это «куда положить результат».
- `err != cudaSuccess` — проверка «операция удалась?». Если нет — `cudaGetErrorString(err)`
  превращает код в читаемый текст.
- **Почему проверять каждый вызов:** CUDA-ошибки часто не роняют программу, а тихо
  оставляют мусор/недоделанную работу. Не проверил — отлаживаешь несуществующее.

## 4. Что такое `cudaError_t` и `cudaDeviceProp` (для второй части задания)

- `cudaError_t` — перечисление кодов статуса (`cudaSuccess`, `cudaErrorInvalidValue`, …).
- `cudaDeviceProp` — структура-«паспорт» устройства: имя, compute capability, память,
  число SM и т.д. Объявляется как обычная переменная:
  ```cuda
  cudaDeviceProp prop;
  cudaGetDeviceProperties(&prop, 0);   // заполнить паспорт устройства №0
  printf("%s\n", prop.name);
  ```
  Как видно, то же правило: адрес (`&prop`) — куда положить результат, второй аргумент —
  номер устройства.

## 5. Указатели в минимуме (если подзабыл синтаксис)

`int count` — переменная (коробка с числом). `&count` — её **адрес** (где коробка стоит).
Функция пишет итог по адресу: `cudaGetDeviceCount(&count)`. В самой функции это `int* p`,
а внутри `*p = ...`. Так работает весь CUDA-API: «вход даю значением, результат кладу по
адресу».

## 6. Полный образец готовой hello-программы — с проверкой ошибки в хелпере

```cuda
#include <cstdio>
#include <cuda_runtime.h>

static bool check(cudaError_t err, const char* what) {
    if (err != cudaSuccess) {
        printf("%s failed: %s\n", what, cudaGetErrorString(err));
        return false;
    }
    return true;
}

int main() {
    int count = 0;
    if (!check(cudaGetDeviceCount(&count), "cudaGetDeviceCount")) return 1;

    printf("CUDA devices: %d\n", count);

    for (int i = 0; i < count; ++i) {
        cudaDeviceProp prop;
        if (!check(cudaGetDeviceProperties(&prop, i), "cudaGetDeviceProperties")) return 1;
        printf("Device %d: %s\n", i, prop.name);
    }
    return 0;
}
```

**Задание теперь выглядит так:** прочитай разбор, набери свой вариант (можно менять имена,
формат вывода — по вкусу), скомпилируй, запусти и ответь на вопросы в `notes.md`.
Проверка ошибок обязательна — это то, ради чего задание.

## 7. Сборка и запуск

```bash
cd ~/Projects/cuda-cpp-lab/m2-cuda-env/exercises/hello-cuda
nvcc hello.cu -o hello
./hello
```
