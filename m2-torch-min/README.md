# M2. PyTorch-минимум (2 недели, ~10 ч)

> Старт: скопируй `common/templates/notes.md` и `worklog.md` сюда.

## Цель модуля

Вторая половина цели курса — встраивание ядер в PyTorch. Чтобы это не было магией,
нужно: свободно работать с тензорами, понимать autograd, уметь обучить модель
и профилировать, где считает torch. Профиль в этом модуле — «ML/GPU-инженер»,
поэтому ML-концепты (слои, веса, градиентный спуск) закрываются здесь же.

## Программа

### Неделя 1 — тензоры и autograd

- Установка: `pip install torch --index-url https://download.pytorch.org/whl/cu121`
  (или актуальный wheel с CUDA — проверить `torch.cuda.is_available()`);
- тензоры: создание, `dtype`, `device` (CPU vs GPU — уже здесь!), операции;
- **формы и представления:** `view`/`reshape`, `transpose`/`permute`, `contiguous`,
  broadcasting — на каждом примере рисовать форму на бумажке;
- `einsum` — минимум 5 примеров руками (dot, matmul, batched matmul);
- autograd: `requires_grad`, `backward()`, `.grad` — счёт градиентов вручную сверить
  с расчётом (маленький пример на бумажке vs код).

### Неделя 2 — обучение и профилирование

- `nn.Module`: свой MLP для MNIST (784→128→10), обучение 5 эпох, accuracy;
- цикл обучения руками (без Trainer): loss, optimizer, `zero_grad/backward/step`;
- `torch.profiler`: профиль обучения — что занимает время, где CPU, где GPU;
- **бенчмарк matmul CPU vs GPU:** квадратные матрицы 512/1024/2048/4096, времена,
  GFLOPS (посчитать руками!), запись в `worklog.md` — этот ворклог станет эталоном
  сравнения в M5.

## Упражнения

1. **Формы:** 10 задач «что выведет `.shape`» (broadcasting + transpose) — в exercises/.
2. **einsum:** 5 выражений написать и проверить против явных операций.
3. **MNIST:** полный цикл обучения + график loss (matplotlib) + accuracy.
4. **Профайлер:** профиль обучения MNIST, топ-5 операций по времени, конспект в notes.
5. **Бенчмарк matmul:** таблица CPU/GPU × размеры, GFLOPS, вывод «во сколько раз GPU быстрее
   на моих размерах» в `worklog.md`.
6. **Прикладная линия — оценка prefill (математика на бумажке):** посчитай FLOP prefill
   27B-модели на промпте в 42k токенов (формула ≈ `2 × N_параметров × N_токенов`), прикинь
   время при пиках FLOPS серверного класса — и сверь с наблюдаемым на работе (замер TTFT
   ~3.7–4.5 с на 42k промпта, анонимизированно). Запиши расчёт в `notes.md`: эта же логика
   вернётся в M5 как roofline-кейс.

## Артефакт

- Обученная модель MNIST (weights + код) в `exercises/mnist/`;
- ворклог с бенчмарком matmul — цифры, к которым вернёмся в M5.

## Чек-лист самопроверки

- [ ] Предсказываю `.shape` после цепочки view/transpose/broadcasting без запуска
- [ ] Объясняю autograd и могу посчитать простой градиент руками и сверить
- [ ] Пишу цикл обучения с нуля (помню порядок zero_grad/backward/step)
- [ ] Читаю отчёт torch.profiler и называю топ операций по времени
- [ ] Знаю GFLOPS своего GPU на matmul (из ворклога) и могу обосновать цифру
- [ ] Объясняю, почему decode большой модели — memory-bound, а prefill — compute-bound

## Материалы

- Learn the Basics: https://pytorch.org/tutorials/ (раздел Learn the Basics — подряд, он небольшой)
- PyTorch 60-minute blitz: https://pytorch.org/tutorials/beginner/deep_learning_60min_blitz.html
- torch.profiler: https://pytorch.org/tutorials/recipes/recipes/profiler_recipe.html
- Разборы на GPU MODE (обзорно, вернёмся в M7–M8): https://github.com/gpu-mode/lectures
- Deep-ML (доп. задачи по M2): [подборка](../deep-ml.md#m2--pytorch-минимум)

## Повторное прохождение

Пере-обучить MNIST с нуля + заново бенчмарк matmul и сравнить цифры двух проходов
(должно сходиться ±5% — если нет, искать, что поменялось в замере).
