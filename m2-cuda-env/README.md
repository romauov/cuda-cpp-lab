# M2. Окружение CUDA и инвентаризация железа (1 неделя, ~6 ч)

> Старт: скопируй `common/templates/notes.md` и `worklog.md` сюда. Упражнения — в `exercises/`.
> **Сначала теория:** [`theory.md`](theory.md).

**Требует:** M0 (C++: указатели, CMake, сборка из нескольких файлов) и M1 (PyTorch уже
работает на GPU через драйвер; теперь ставим CUDA Toolkit).
**Даёт для:** M3 (первые ядра, `nvcc`, CMake с CUDA), M4–M5 (`ncu`, bandwidth), M6 (vLLM
требует совместимый CUDA Toolkit), M7–M8 (инференс NER и расширения).

## Цель модуля

- CUDA Toolkit установлен и работает: `nvcc` компилирует `.cu`, CMake-проект собирается одной командой;
- понятны возможности и границы железа (compute capability, память, драйвер);
- таблица свойств GPU сохранена в `worklog.md` как база для всех дальнейших замеров.

## Шаги

### 1. Установка CUDA Toolkit (~1.5 ч)

Драйвер уже стоит (`nvidia-smi` показывает GPU), PyTorch из M1 уже работал на GPU.
Ставим Toolkit из репозитория NVIDIA (apt/dnf по инструкции developer.nvidia.com/cuda-downloads →
Linux → дистрибутив). Версия Toolkit — подходящая под драйвер и PyTorch (у нас 13.1).

Проверка:

```bash
nvidia-smi                    # GPU виден, драйвер работает
nvcc -V                       # версия компилятора
```

### 2. Первый `.cu` + CMake (~1.5 ч)

- `exercises/hello-cuda/` — минимальная программа: `cudaGetDeviceCount`/`cudaGetDeviceProperties`
  (имя GPU, свойства), компиляция `nvcc` вручную и через CMake;
- `exercises/device-query/` — то же через CMake (`find_package(CUDAToolkit)`), build в `build/`,
  одна команда запуска. CMake уже пройден в M0, этап 3: здесь ты пишешь `CMakeLists.txt`
  осознанно (и можешь сверить с готовым примером).

Код кладём прямо в папку задания (`exercises/hello-cuda/`), отдельной папки `solutions/` нет.

### 3. Осмотр cuda-samples (~1 ч)

Клонировать https://github.com/NVIDIA/cuda-samples, собрать 1–2 простых примера,
запустить, найти в выводе знакомые поля. Цель — увидеть живую экосистему, не читать всё.

### 4. VS Code (~0.5 ч)

Расширения: C/C++ (Microsoft), CMake Tools, CUDA-синтаксис. Убедиться, что подсветка `.cu` работает.

## Артефакт

- hello-cuda собирается одной командой и печатает свойства GPU;
- в `worklog.md` — инвентаризация железа (device-query);
- в корневом трекере статус M2 → ✅ с датой.

## Чек-лист самопроверки

- [ ] Могу объяснить, что такое compute capability моего GPU и почему это важно
- [ ] Знаю объём VRAM и скажу, почему проекты курса ≤ 6 ГБ
- [ ] Собираю CUDA-проект по рецепту `cmake -B build && cmake --build build`
      (и объясняю, что делает `find_package(CUDAToolkit)` и `CUDA::cudart`)
- [ ] Знаю, где живёт CUDA Toolkit (`which nvcc`), и могу назвать версию
- [ ] Объясняю, почему `cudaGetDeviceCount` возвращает `cudaError_t`, а число кладёт по `&count`

## Материалы

- CUDA Downloads: https://developer.nvidia.com/cuda-downloads
- CUDA Installation Guide: https://docs.nvidia.com/cuda/cuda-installation-guide-linux/
- cuda-samples: https://github.com/NVIDIA/cuda-samples
- Deep-ML (доп. задачи, в M2 не нужны): [подборка по модулям](../deep-ml.md)

## Повторное прохождение

Пройти заново `hello-cuda` и `device-query` без подглядывания.
