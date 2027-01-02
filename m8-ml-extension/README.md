# M8. ML-ядра, PyTorch-расширение и своё ядро (4–5 недель, ~28–34 ч)

> Старт: скопируй `common/templates/notes.md` и `worklog.md` сюда. Упражнения — в `exercises/`.
> **Сначала теория:** [`theory.md`](theory.md).

**Требует:** M0 (C++: функции, ссылки, заголовки), M3–M5 (CUDA: индексация, shared,
редукции, tiling, `ncu`), M6 (CUB/cuBLAS, WMMA/PTX обзорно), M7 (работающий сервис и
измеренное узкое место).
**Даёт для:** M9 — готовое своё ядро в сервисе и ворклоги для портфолио.

## Цель модуля

1. **Короткий блок шаблонов C++** — ровно столько, сколько нужно для CUDA-ядер
   (`BLOCK_SIZE` как `template <int>`, `static_assert`) и для `AT_DISPATCH` в расширении.
2. **ML-примитивы на CUDA со строгой сверкой против torch:** softmax по строке, LayerNorm,
   mini-attention (SDPA); численная устойчивость, допуски, `ncu`-разбор.
3. **PyTorch-расширение:** собрать своё ядро как C++/CUDA extension (`TORCH_CHECK`,
   `AT_DISPATCH`, `pybind`), проверить `pytest`, замерить против torch.
4. **Своё CUDA-ядро под узкое место из M7**, встроенное в сервис анонимизации, с бенчмарком
   **до/после** и обоснованием, почему ускорилось (или почему нет).

## Программа

### Неделя 1 — шаблоны C++ и softmax по строке

- шаблоны: `template <typename T>`, `template <int BLOCK_SIZE>`, `static_assert`;
  инстанцирование, зачем `BLOCK_SIZE` компилятору (размер `__shared__`-массива);
- softmax по строке: max-trick (без него fp16/fp32 дают `inf`), редукции из M4
  (shared → warp shuffle); версии naive → warp → block;
- сверка `torch.allclose` против `torch.softmax` (осознанный выбор rtol/atol), бенчмарк на
  строках 128/512/4096, `ncu`-разбор.

### Неделя 2 — LayerNorm и mini-attention

- LayerNorm (и/или RMSNorm): mean/var по строке + аффинное преобразование; аккумулятор
  редукции в fp32 (fp16-аккумуляция — классическая ошибка); сверка с `torch.nn.LayerNorm`,
  бенчмарк;
- mini-attention (scaled dot-product): seq ≤ 512, `d_model` ≤ 64 (в 6 ГБ); Q@Kᵀ → scale →
  softmax → @V из своих блоков (GEMM из M5 в простой версии + softmax этой недели); сверка с
  `torch.nn.functional.scaled_dot_product_attention`;
- **online softmax — знакомство:** конспект, как flash-attention не материализует полную
  матрицу score (пока читаем и понимаем, не пишем).

### Неделя 3 — PyTorch-расширение

- `torch.utils.cpp_extension`: `.cpp` + `.cu`, `PYBIND11_MODULE`, сборка (setup.py /
  `load`), `TORCH_CHECK` для входов (dtype, contiguous, форма), `AT_DISPATCH_FLOATING_TYPES`
  для типов;
- свой op (например, fused bias+ReLU или softmax) доступен из Python как `torch.ops`/функция;
- `pytest`-тесты: формы, dtype, границы, `allclose` против torch, CUDA-only вызов;
- бенчмарк: `torch.cuda.synchronize`, прогрев, медиана; сравнение с torch-экспортом.

### Неделя 4–5 — своё ядро под узкое место сервиса M7

- взять из `m7-anonymization-service/worklog.md` названное число (этап, который реально
  доминирует), сформулировать гипотезу: какое ядро/операцию ускоряем (например,
  предобработка/токенизация-выравнивание, батч NER-инференс, редукция/NMS-подобный шаг);
- реализовать как PyTorch-расширение (или CUDA-библиотеку, вызываемую из сервиса),
  встроить в сервис анонимизации, проверить корректность на тестах M7;
- замер **до/после** на одинаковом наборе запросов (20–50 текстов): задержка этапа и
  end-to-end, пропускная способность, `ncu`-причины;
- если выигрыша нет — честно записать почему (память/оверхед запуска/мало работы на поток)
  и что бы делал дальше; критерии «своё ядро vs библиотека» из M6 §5.

## Упражнения (`exercises/`)

1. `templates-cpp/` — мини-примеры шаблонов (`template <typename>`, `template <int
   BLOCK_SIZE>`, `static_assert`) и чтение ошибки инстанцирования.
2. `softmax/` — naive → warp-редукция → block-редукция; сверка с torch, бенчмарк, `ncu`.
3. `layernorm/` — mean/var/аффинное, fp32-аккумулятор, сверка с `torch.nn.LayerNorm`.
4. `attention/` — mini-attention (SDPA-сверка) + конспект online softmax.
5. `extension/` — PyTorch-расширение (`TORCH_CHECK`, `AT_DISPATCH`), `pytest`, бенчмарк
   против torch.
6. `service-kernel/` — своё ядро под узкое место M7, встроенное в сервис, бенчмарк до/после
   и разбор в `worklog.md`.

## Артефакт

- CUDA-ядра softmax/LayerNorm/mini-attention со сверкой против torch и бенчмарками;
- PyTorch-расширение, собираемое и проходящее `pytest`;
- **своё ядро в сервисе анонимизации** с бенчмарком до/после и объяснением выигрыша;
- `worklog.md`: таблицы «своё vs torch», `ncu`-разбор, выводы.

## Чек-лист самопроверки

- [ ] Объясняю `template <int BLOCK_SIZE>` и зачем `static_assert` в CUDA-ядре
- [ ] Объясняю max-trick, fp32-аккумуляцию редукций и что ломается без них
- [ ] Мои softmax/LayerNorm/attention сверяются с torch/SDPA в осознанных допусках
- [ ] Собираю PyTorch-расширение, ставлю `TORCH_CHECK`/`AT_DISPATCH`, пишу тесты
- [ ] Пересказываю идею online softmax без конспекта
- [ ] Читаю `ncu`-отчёт своего ML-ядра и называю bound числом
- [ ] Своё ядро встроено в сервис M7 и даёт измеримый выигрыш (или обоснованный отказ)

## Материалы

- PyTorch C++/CUDA extension tutorial: https://pytorch.org/tutorials/advanced/cpp_extension.html
- PyTorch `torch.utils.cpp_extension`: https://pytorch.org/docs/stable/cpp_extension.html
- PyTorch SDPA docs: https://pytorch.org/docs/stable/generated/torch.nn.functional.scaled_dot_product_attention.html
- GPU MODE, лекции по flash attention и softmax: https://github.com/gpu-mode/lectures
- FlashAttention paper/blog (обзорно): https://arxiv.org/abs/2205.14135
- cuda-samples (WMMA, reduction, transpose): https://github.com/NVIDIA/cuda-samples
- Deep-ML (доп. задачи по M8): [подборка](../deep-ml.md#m8--ml-ядра-и-расширение)

## Повторное прохождение

Переписать softmax с нуля (warp-редукция) и сверить с torch — «с первого раза корректно»;
собрать расширение с чистой папки и повторить бенчмарк до/после для своего ядра.
