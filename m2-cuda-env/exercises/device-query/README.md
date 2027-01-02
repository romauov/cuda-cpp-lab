# Упражнение: device-query (M2, шаг 2б)

Теперь сборка через CMake и детальный опрос железа. Код пишешь сам.

## Задание

Файл `device-query.cu` + `CMakeLists.txt`, который:

1. печатает свойства устройства 0 через `cudaGetDeviceProperties`:
   - имя, compute capability (`major.minor`),
   - количество SM (`multiProcessorCount`),
   - суммарная память (переведи в ГБ сам — это расчёт, который вернётся в M4),
   - максимум потоков на блок и на SM (`maxThreadsPerBlock`, `maxThreadsPerMultiProcessor`),
   - размер shared memory на блок (`sharedMemPerBlock`),
   - тактовая частота и версия драйвера/runtime (какие поля есть — найди в структуре);
2. собирается одной командой:

   ```bash
   cmake -B build
   cmake --build build
   ./build/device-query
   ```

## Требования к CMakeLists.txt

- `cmake_minimum_required(VERSION 3.24)`;
- `find_package(CUDAToolkit REQUIRED)`;
- executable + линковка `CUDA::cudart`;
- никаких абсолютных путей — всё через targets.

## Критерии сдачи

- [ ] Сборка одной командой с чистого клона (проверь: удалите `build/` и соберите заново)
- [ ] В выводе — все перечисленные свойства
- [ ] В `notes.md`: выписаны compute capability и объём VRAM — они нам уже понадобились
      (напомни, какие решения в курсе на них опирались)

## Почему это не бессмысленная формальность

Эта таблица свойств станет базой твоего ворклога: пиковая bandwidth (M3), максимум
потоков и shared memory (M4), число SM для понимания parallelism (M5) — всё отсюда.
Сохрани вывод в `worklog.md` как «инвентаризацию железа».
