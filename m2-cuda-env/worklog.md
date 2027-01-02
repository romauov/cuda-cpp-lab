# Ворклог — M2. Окружение и инвентаризация железа

> Замеры и результаты прогонов. Каждая сессия — секция с датой.
> Формат: что решал → чем мерил → числа/вывод → вывод. Без выводов замер бесполезен.

## Проход 1

### Сессия 1 — 2026-12-26

#### Задача 1: количество CUDA-устройств (`cuda_device.cu`)

- **Источник:** [cuda_device.cu](exercises/hello-cuda/cuda_device.cu)
- **Метод:** ручная сборка `nvcc cuda_device.cu -o cudadevice`, запуск на RTX 3060 Laptop
- **Результат:** выводит количество устройств CUDA
- **Вывод:**
  ```text
  CUDA devices: 1
  ```
- **Заключение:** окружение работает, GPU виден (1 устройство).

#### Задача 2: список устройств с именем (`cuda-device-list.cu`)

- **Источник:** [cuda-device-list.cu](exercises/hello-cuda/cuda-device-list.cu)
- **Метод:** ручная сборка `nvcc cuda-device-list.cu -o cudadevicelist`, запуск на RTX 3060 Laptop
- **Результат:** выводит число устройств и имя каждого через `cudaGetDeviceProperties`; ошибки проверяются хелпером `check`
- **Вывод:**
  ```text
  CUDA devices: 1
  Device 0: NVIDIA GeForce RTX 3060 Laptop GPU
  ```
- **Заключение:** перечисление устройств корректно; имя совпадает с реальной картой.

### Вопросы к себе (закрыть в notes.md)

- [ ] Почему `&count` перед `count` обязателен, а `cudaGetDeviceCount` возвращает `cudaError_t`, а не число
- [ ] Что напечатает программа и какой код возврата будет, если CUDA-карт нет
- [ ] Почему `for (int i = 0; i < count; ++i)` — с `;`, а не с `,`

#### Задача 3: паспорт железа (`device-query.cu` + CMake)

- **Источники:** [device-query.cu](exercises/device-query/device-query.cu), [CMakeLists.txt](exercises/device-query/CMakeLists.txt)
- **Метод:** `cmake -B build && cmake --build build`, запуск `./build/device-query` на RTX 3060 Laptop
- **Вывод:**

  ```text
  CUDA devices: 1
  Device 0: NVIDIA GeForce RTX 3060 Laptop GPU
    compute capability: 8.6
    SM count: 30
    global memory: 5.67 GB
    max threads per block: 1024
    max threads per SM: 1536
    shared memory per block: 49152 bytes
  ```

- **Память vs `nvidia-smi`:** `nvidia-smi` показывает 6144 MiB (6.00 GiB) всего, CUDA
  `totalGlobalMem` отдаёт 5.67 GiB — ~300–350 MiB зарезервировано драйвером/дисплеем.
  **Бюджет VRAM = `totalGlobalMem` (5.67 GiB), а не наклейка «6 GB».**

### Инвентаризация железа

- **GPU:** NVIDIA GeForce RTX 3060 Laptop, compute capability **8.6** (Ampere, sm_86)
- **SM:** 30
- **VRAM:** 5.67 GiB доступно CUDA (6144 MiB всего по `nvidia-smi`)
- **max threads/block:** 1024; **max threads/SM:** 1536
- **shared memory/block:** 49152 байт (48 КБ)
- **Драйвер:** 595.112.07; **CUDA Toolkit:** 13.1 (nvcc V13.1.115); **CMake:** 3.28.3
