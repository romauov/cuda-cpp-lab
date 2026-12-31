# M6. Интеграция ядра в PyTorch (2–3 недели, ~15 ч)

> Старт: скопируй `common/templates/notes.md` и `worklog.md` сюда.

## Цель модуля

Собрать мост «CUDA-ядро ↔ PyTorch»: свой оператор как C++ extension, с корректными
проверками входов, бенчмарком против torch и тестами. После этого модуля фраза
«написал кастомную CUDA-операцию для PyTorch» — не лозунг, а строка в резюме.

## Программа

### Неделя 1 — механика extension

- Строим extension через `torch.utils.cpp_extension` (JIT-вариант `load()` для начала,
  setup.py — для финального вида);
- анатомия вызова: Python-тензор → C++ `at::Tensor` → указатель на CUDA-данные (`data_ptr`)
  → наш kernel;
- проверки входов через `TORCH_CHECK`: device (cuda vs cpu), dtype, contiguous, размеры —
  на каждом чек-е пишем, что он ловит;
- шаблоны по типу данных: `AT_DISPATCH_FLOATING_TYPES` (зачем нужен dispatch по dtype и как
  он связан с шаблонами из M1) — обзорно;
- `exercises/relu-ext/`: простейший op (ReLU) — пройти весь цикл с минимальным kernel'ом.

### Неделя 2 — свой осмысленный op

- `exercises/sigmoid-ext/` (или saxpy-обёртка — выбор по вкусу): kernel + C++-обвязка +
  Python-обёртка;
- тесты: `pytest` — корректность против `torch.sigmoid`/`torch.relu` на случайных данных,
  крайние случаи (нули размерности, неcontiguous вход — проверить, что чеки работают);
- бенчмарк: свой op vs torch-native vs `torch.compile` (три строки в ворклог:
  время, скорость, вывод — когда своё ядро имеет смысл).

### Неделя 3 — autograd (обзорно + по желанию глубже)

- Как устроен custom autograd (`torch.autograd.Function` с CUDA-ядром в forward) —
  один пример: forward через наше ядро, backward через torch-native;
- концепт: что должно жить в backward и почему мы пока не пишем его вручную
  (полный custom backward — уже специализация, не база).

## Артефакт

- Рабочий extension: свой op вызывается из Python, проходит тесты, бенчмаркается
  против torch — в папке задания;
- `worklog.md`: таблица «свой op vs torch vs torch.compile» с выводом.

## Чек-лист самопроверки

- [ ] Объясняю путь тензора от Python до указателя в kernel и что может пойти не так на каждом шаге
- [ ] Мои TORCH_CHECK'и ловят cpu-тензор, fp16 вместо fp32 и неcontiguous вход — и я знаю, зачем каждый
- [ ] Знаю, когда своё ядро выигрывает у torch, и могу показать на цифрах
- [ ] Собираю extension с нуля на чистой машине по своему же README (проверка воспроизводимости)

## Материалы

- Custom C++/CUDA Extensions tutorial: https://pytorch.org/tutorials/advanced/cpp_extension.html
- `torch.utils.cpp_extension` API: https://pytorch.org/docs/stable/cpp_extension.html
- PyTorch autograd mechanics (обзорно): https://pytorch.org/docs/stable/notes/autograd.html
- Deep-ML (доп. задачи по M6): [подборка](../deep-ml.md#m6--интеграция-в-pytorch)

## Повторное прохождение

Собрать extension на «чистой» venv с нуля по своему README — это же репетиция
инженерной чистоты репозитория.
