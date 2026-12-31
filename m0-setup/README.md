# M0. Окружение и инвентаризация железа (1 неделя, ~6 ч)

> Статус трекера: ⬜ → 🟨 при старте.

> M0 не требует знания C++: в упражнениях минимальный код, который надо собрать и запустить.
> Что означают `&count`, `*` и `for` — разбираем в M1, к M0 это не требуется.

## Цель модуля

- CUDA Toolkit установлен и работает: `nvcc` компилирует `.cu`, готовый CMake-проект собирается одной командой;
- понятны возможности и границы железа (compute capability, память, драйвер).

## Шаги

### 1. Установка CUDA Toolkit (~1.5 ч)

Драйвер уже стоит (595.x — `nvidia-smi` показывает GPU). Ставим Toolkit из репозитория NVIDIA
(apt/dnf по инструкции developer.nvidia.com/cuda-downloads → выбрать Linux → дистрибутив).

Проверка:

```bash
nvidia-smi                    # GPU виден, драйвер работает
nvcc -V                       # версия компилятора
```

### 2. Первый `.cu` + CMake (~1.5 ч)

- `exercises/hello-cuda/` — минимальная программа: `cudaGetDeviceProperties`
  (название GPU, SM-число, compute capability, объём памяти), компиляция `nvcc` вручную и через CMake;
- `exercises/device-query/` — то же через CMake (`find_package(CUDAToolkit)`), build в `build/`,
  одна команда запуска. CMake пока запускаем по готовому `CMakeLists.txt` — писать его с нуля
  научимся в M1, этап 3.

Код кладём прямо в папку задания (`exercises/hello-cuda/`), отдельной папки `solutions/` нет.

### 3. Осмотр cuda-samples (~1 ч)

Клонировать https://github.com/NVIDIA/cuda-samples, собрать 1–2 простых примера,
запустить, найти в выводе знакомые поля. Цель — увидеть живую экосистему, не читать всё.

### 4. VS Code (~0.5 ч)

Расширения: C/C++ (Microsoft), CMake Tools, CUDA-синтаксис. Убедиться, что подсветка `.cu` работает.

## Артефакт

- hello-cuda собирается одной командой и печатает свойства GPU;
- в `worklog.md` — инвентаризация железа (device-query);
- в корневом трекере статус M0 → ✅ с датой.

## Чек-лист самопроверки

- [ ] Могу объяснить, что такое compute capability моего GPU и почему это важно
- [ ] Знаю объём VRAM и скажу, почему проекты курса ≤ 6 ГБ
- [ ] Запускаю готовый CMake-проект по рецепту `cmake -B build && cmake --build build`
      (писать `CMakeLists.txt` с нуля — M1 этап 3)
- [ ] Знаю, где живёт CUDA Toolkit (`which nvcc`), и могу назвать версию

## Материалы

- CUDA Downloads: https://developer.nvidia.com/cuda-downloads
- CUDA Installation Guide: https://docs.nvidia.com/cuda/cuda-installation-guide-linux/
- cuda-samples: https://github.com/NVIDIA/cuda-samples
- Deep-ML (доп. задачи, в M0 не нужны): [подборка по модулям](../deep-ml.md)

## Повторное прохождение

Пройти заново `hello-cuda` и `device-query` без подглядывания.
