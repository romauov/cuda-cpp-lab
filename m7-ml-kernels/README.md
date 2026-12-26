# M7. ML-ядра: softmax, LayerNorm, mini-attention (3–4 недели, ~25 ч)

> Старт: скопируй `common/templates/notes.md` и `worklog.md` сюда.

## Цель модуля

Писать реальные ML-примитивы, которые живут во всех трансформерах, — со строгой
численной сверкой против PyTorch. Это модуль, где CUDA и PyTorch впервые работают
как одна связка в обе стороны: и ядра, и эталоны, и профилирование.

## Программа

### Неделя 1 — softmax по строке

- Наивная версия: блок на строку (row-wise softmax), двойная редукция (max, затем sum);
- численная устойчивость: max-trick — почему без него fp16/fp32 дают inf;
- корректность: `torch.allclose` против `torch.softmax` (осознанно выбираем допуск —
  rtol/atol для fp32);
- `exercises/softmax/`: версии naive → с warp-редукцией (из M4!) → с block-редукцией;
- бенчмарк против `torch.softmax` на разных формах (строки 128/512/4096).

### Неделя 2 — LayerNorm

- `exercises/layernorm/`: mean/var по строке + аффинное преобразование;
- правило accumulate в fp32: почему даже fp32-вход считаем редукции в fp32
  (а fp16-вариант — обязательно; fp16-аккумуляция редукции = классическая ошибка);
- сверка с `torch.nn.LayerNorm` (с весами и bias), бенчмарк.

### Неделя 3 — mini-attention

- `exercises/attention/`: scaled dot-product attention для малых размеров
  (seq ≤ 512, d_model ≤ 64, чтобы влезть в 6 ГБ): Q@Kᵀ → scale → softmax → @V;
- сначала из своих блоков (GEMM из M5 в простой версии + softmax из этой недели);
- сверка с `torch.nn.functional.scaled_dot_product_attention` (SDPA);
- **online softmax — знакомство:** конспект, как flash-attention обходит materialization
  полного score-матрица (пока читаем и понимаем, не пишем — это уже специализация).

### Неделя 4 — ворклог и выводы

- Итоговая таблица: свои ядра vs torch-native (и SDPA) по всем примитивам, время и вывод;
- разбор через `ncu` одного своего ML-ядра: где bound и что бы делали дальше;
- конспект «численные ловушки ML-ядер» (устойчивость, точность аккумулятора, допуски).

## Артефакт

- `worklog.md`: таблицы softmax/LayerNorm/attention — своё vs torch, с допусками и выводами;
- конспект online softmax (это частый вопрос на собеседованиях по kernel-инженерии).

## Чек-лист самопроверки

- [ ] Объясняю max-trick и могу показать, что без него ломается
- [ ] Объясняю, почему редукции аккумулируются в fp32, и что сломается иначе
- [ ] Моё attention-ядро сверяется с SDPA в пределах осознанно выбранных допусков
- [ ] Пересказываю идею online softmax своими словами (без конспекта)
- [ ] Читаю ncu-отчёт своего ML-ядра и называю bound

## Материалы

- GPU MODE, лекции по flash attention и softmax (важный источник): https://github.com/gpu-mode/lectures
- FlashAttention paper/blog (обзорно, для конспекта): https://arxiv.org/abs/2205.14135
- PMPP, глава про attention (точечно)
- PyTorch SDPA docs: https://pytorch.org/docs/stable/generated/torch.nn.functional.scaled_dot_product_attention.html
- Deep-ML (доп. задачи по M7): [подборка](../deep-ml.md#m7--ml-ядра)

## Повторное прохождение

Переписать softmax с нуля (warp-редукция) и сверить с torch — «с первого раза корректно».
