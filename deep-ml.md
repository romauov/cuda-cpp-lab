# Deep-ML — банк дополнительных задач по модулям

> Это **дополнительный, необязательный** банк задач. Основной маршрут курса — задания в
> `exercises/...` и артефакты модулей; Deep-ML берём точечно, когда тема уже пройдена
> и хочется закрепить её или проверить себя.

Сайт: https://www.deep-ml.com/problems — ссылки ниже ведут на конкретные задачи.
Все ссылки проверены 02.01.2027 (ответ 200, названия совпадают).

## Как пользоваться

- На сайте большинство задач — на Python/NumPy/PyTorch; категория **`cuda`** — это CUDA C++
  (в стартовом файле заглушки `__global__`-ядер). Проверка на сайте, но полезнее переносить
  условие в свой локальный `.cu` + CMake-проект и запускать на своей 3060 — заодно практика
  `nvcc`/CMake/ошибок.
- Не решать задачи модуля раньше, чем пройдена его теория. Достаточно 1–3 задач на модуль;
  проходить весь список не нужно.
- Каждую решённую фиксировать в `notes.md` (идея, где ошибся) или в `worklog.md`, если это
  замер. Уровень (`easy` / `medium` / `hard`) — как на сайте.
- Это не замена заданиям курса: своё решение всё равно пишется с нуля, Deep-ML — только
  дополнительная проверка.
- Базового C++-тренажёра на Deep-ML нет: необязательные C++-задачи — LeetCode
  (`m0-cpp-min/exercises/leetcode/README.md`).

## M0 — C++-основы для CUDA

Отдельных задач не нужно: M0 закрывается упражнениями модуля (этапы 1–3 + `diagnostic-cpp` +
`small-tasks`). При желании — необязательный банк LeetCode по этапам M0.

## M1 — PyTorch-минимум

| ID | Задача | Уровень | Зачем в M1 |
|---|---|---|---|
| [881](https://www.deep-ml.com/problems/881) | Reshape and Transpose a Tensor | easy | Формы и представления: прогрев на `view`/`transpose` |
| [882](https://www.deep-ml.com/problems/882) | Add a Bias Vector to a Batch via Broadcasting | easy | Broadcasting на практике |
| [884](https://www.deep-ml.com/problems/884) | Compute a Gradient with PyTorch Autograd | easy | Autograd: `requires_grad`/`backward()` |
| [898](https://www.deep-ml.com/problems/898) | Backprop a Linear Layer by Hand | easy | Ручной backprop сверить с autograd |
| [886](https://www.deep-ml.com/problems/886) | Run One Training Step: Forward, Loss, Backward, Optimizer | easy | Порядок шагов учебного цикла |
| [414](https://www.deep-ml.com/problems/414) | Compute Arithmetic Intensity and Classify Bottleneck | easy | Мост к M5/M6: AI = FLOP/байт |
| [416](https://www.deep-ml.com/problems/416) | Compute Attention Memory Traffic and FLOPs | medium | Посчитать FLOPs и трафик attention |
| [417](https://www.deep-ml.com/problems/417) | Classify LLM Prefill vs Decode as Compute-Bound or Memory-Bound | medium | Prefill vs decode — та же логика, что в оценке prefill |

## M2 — Окружение CUDA и инвентаризация железа

Отдельных задач не нужно: M2 закрывается своими `hello-cuda` и `device-query`.

## M3 — CUDA-основы

| ID | Задача | Уровень | Зачем в M3 |
|---|---|---|---|
| [1674](https://www.deep-ml.com/problems/1674) | Catch a Bad Launch: CUDA Error Checking | easy | Проверка ошибок запуска ядра — закрепление привычки `CUDA_CHECK` |
| [1201](https://www.deep-ml.com/problems/1201) | Your First CUDA Kernel: Thread Index | easy | Первое ядро: `blockIdx`/`threadIdx` |
| [1202](https://www.deep-ml.com/problems/1202) | Vector Addition | easy | `vectorAdd` с сеткой и границами |
| [1203](https://www.deep-ml.com/problems/1203) | Scalar Multiply (a * x) | easy | `saxpy`-основа: индексация и память |
| [1205](https://www.deep-ml.com/problems/1205) | Grid-Stride Loop: Square Each Element | easy | Grid-stride цикл — шаблон для массивов любого размера |
| [1204](https://www.deep-ml.com/problems/1204) | ReLU Activation | easy | Элементарное ядро с ветвлением |
| [1206](https://www.deep-ml.com/problems/1206) | Add Two Matrices (2D Grid) | medium | 2D-сетка и индексация |
| [1675](https://www.deep-ml.com/problems/1675) | Sigmoid and GELU with `__device__` Functions | easy | `__device__`-функции; пригодится в M8 |
| [1677](https://www.deep-ml.com/problems/1677) | Matrix-Vector Multiply: One Thread per Row | easy | Один поток на строку — подготовка к редукциям |
| [1678](https://www.deep-ml.com/problems/1678) | RGB to Grayscale with a 2D Grid | easy | Совпадает с мини-проектом grayscale из M3 |
| [1679](https://www.deep-ml.com/problems/1679) | 3x3 Box Blur with Edge Handling | medium | Границы и halo — мост к shared memory в M4 |

## M4 — Память и синхронизация

| ID | Задача | Уровень | Зачем в M4 |
|---|---|---|---|
| [1207](https://www.deep-ml.com/problems/1207) | Parallel Reduction: Array Sum | medium | Редукция массива: базовый вариант |
| [1189](https://www.deep-ml.com/problems/1189) | Parallel Reduction (Block Sum) CUDA Kernel | medium | Блочная редукция — лестница M4 |
| [1208](https://www.deep-ml.com/problems/1208) | Dot Product | medium | Свернуть редукцию с умножением |
| [1312](https://www.deep-ml.com/problems/1312) | Warp Shuffle Reduction | medium | `__shfl_down_sync` без shared |
| [1313](https://www.deep-ml.com/problems/1313) | Inclusive Prefix Scan | hard | Scan — следующий уровень после редукции |
| [1311](https://www.deep-ml.com/problems/1311) | Histogram with Atomic Adds | medium | `atomicAdd`: global vs shared-версия |
| [1310](https://www.deep-ml.com/problems/1310) | 1D Convolution with Shared-Memory Halo | medium | Shared memory и границы (halo) |
| [1309](https://www.deep-ml.com/problems/1309) | Coalesced Matrix Transpose | medium | Tiled transpose + coalescing |
| [1316](https://www.deep-ml.com/problems/1316) | Stream Compaction | hard | Опционально: префикс-сумма + scatter |
| [1317](https://www.deep-ml.com/problems/1317) | Segmented Reduction | hard | Опционально: редукция по сегментам |
| [1319](https://www.deep-ml.com/problems/1319) | Bitonic Sort | hard | Опционально: сортировка сетью |
| [1676](https://www.deep-ml.com/problems/1676) | Max and Argmax Reduction | medium | Редукция с индексатором результата |
| [1318](https://www.deep-ml.com/problems/1318) | CSR Sparse Matrix-Vector Multiply | medium | Опционально: разреженные форматы (пригодится в M8) |

## M5 — Оптимизация GEMM

| ID | Задача | Уровень | Зачем в M5 |
|---|---|---|---|
| [1209](https://www.deep-ml.com/problems/1209) | Naive Matrix Multiplication | medium | Самопроверка `v0-naive` |
| [1187](https://www.deep-ml.com/problems/1187) | Tiled Matrix Multiply CUDA Kernel | medium | Самопроверка tiling |
| [2897](https://www.deep-ml.com/problems/2897) | Thread Coarsening in a Tiled Matrix Multiply | medium | Посчитать нагрузки/барьеры и обосновать register tiling |
| [1522](https://www.deep-ml.com/problems/1522) | Register Blocking: Intensity and Register Budget of a Micro-Tile | easy | Бюджет регистров микро-tile — прямо про `v2`/`v3` |
| [415](https://www.deep-ml.com/problems/415) | Roofline Model Analysis for GPU Operations | medium | Roofline-расчёт: где потолок вашей версии |
| [2429](https://www.deep-ml.com/problems/2429) | Half-Precision GEMM: an f16 Accumulator Against an f32 Accumulator | medium | Почему аккумулятор f32 и что даёт fp16/TC |

## M6 — vLLM, инференс и экосистема

| ID | Задача | Уровень | Зачем в M6 |
|---|---|---|---|
| [1302](https://www.deep-ml.com/problems/1302) | INT8 KV-Cache Quantize and Dequantize | medium | Квантизация KV-кэша — перед экспериментами с `kv-cache-dtype` |
| [1436](https://www.deep-ml.com/problems/1436) | Mini-Float Encode and Decode: FP16, BF16, FP8 by Hand | hard | Как устроены fp16/bf16/fp8 (для 6 ГБ стенда) |
| [1437](https://www.deep-ml.com/problems/1437) | Quantization Quality Check: KL Divergence and Top-1 Agreement | medium | Как оценивать потерю качества квантизации |
| [1301](https://www.deep-ml.com/problems/1301) | FlashDecoding: Split-K GQA Decode Attention | hard | Decode-этап attention: GQA и split-K |
| [1306](https://www.deep-ml.com/problems/1306) | Radix Prefix-Tree KV Cache Lookup | medium | Как устроен prefix cache (эксперимент стенда vLLM) |
| [1012](https://www.deep-ml.com/problems/1012) | KV Cache Size Estimator for MLA vs MHA vs GQA | easy | Оценка памяти KV-кэша под 6 ГБ |
| [418](https://www.deep-ml.com/problems/418) | Estimate KV Cache Size from Model Config | medium | Расчёт KV-кэша по конфигу модели |
| [1303](https://www.deep-ml.com/problems/1303) | Static-Shape Decode Step Replay (CUDA Graph Model) | medium | CUDA Graphs и decode-шаг |
| [1434](https://www.deep-ml.com/problems/1434) | Tiled Attention Against the SRAM Budget | medium | Почему tile attention упирается в SRAM/shared |
| [1435](https://www.deep-ml.com/problems/1435) | 2:4 Structured Sparsity and Tensor Core Throughput | easy | Разреженность и Tensor Core'ы — обзорно |
| [425](https://www.deep-ml.com/problems/425) | Continuous Batching (In-Flight Batching) Simulator | medium | Опционально: batching в инференс-серверах |

## M7 — Сервис анонимизации

Профильных задач нет: M7 — прикладной Python/FastAPI-модуль (NER + правила + прокси к LLM +
стриминг), его проверяют свои `pytest`-тесты и замеры. При желании для NER можно взять
теоретические задачи по токенизации/метрикам из M1/M8.

## M8 — ML-ядра и расширение

| ID | Задача | Уровень | Зачем в M8 |
|---|---|---|---|
| [1252](https://www.deep-ml.com/problems/1252) | Fused Row-wise Softmax CUDA Kernel | medium | Softmax по строке — ядро модуля |
| [1314](https://www.deep-ml.com/problems/1314) | Fused RMSNorm CUDA Kernel | medium | Родственник LayerNorm: редукции по строке |
| [1320](https://www.deep-ml.com/problems/1320) | Online Softmax | hard | Онлайн-softmax: после своего softmax и конспекта |
| [1321](https://www.deep-ml.com/problems/1321) | Scaled Dot-Product Attention | hard | Mini-attention из своих блоков |
| [1322](https://www.deep-ml.com/problems/1322) | Tiled Flash Attention | hard | После 1321; можно как разбор алгоритма |
| [2642](https://www.deep-ml.com/problems/2642) | FlashAttention's Tiled Forward Pass: Online Softmax Blocks and HBM Counters | medium | Понимание online-softmax и трафика HBM (Python-теория) |
| [903](https://www.deep-ml.com/problems/903) | Implement a Custom `autograd.Function` | medium | Свой op: forward/backward и границы custom-autograd |
| [1204](https://www.deep-ml.com/problems/1204) | ReLU Activation | easy | Простейшее ядро — обернуть в extension и сверить с torch |
| [1188](https://www.deep-ml.com/problems/1188) | Fused Bias+ReLU CUDA Kernel | medium | Свой op: fused kernel + `TORCH_CHECK` + бенчмарк |
| [1675](https://www.deep-ml.com/problems/1675) | Sigmoid and GELU with `__device__` Functions | easy | Второй op для тестов и сравнения с torch |

## M9 — Полировка и интервью

Профильных задач нет. Раздел **Interview Prep** на Deep-ML можно использовать как дополнительный
тренажёр, а вопросы, на которых запнулся, дописывать в `exercises/interview-questions.md`.
