# M0 — задачи C++ на LeetCode (практика + карточка статистики)

Необязательный банк задач поверх обязательных упражнений M0. Цель — набить руку на C++.
Решения остаются на [leetcode.com](https://leetcode.com/problemset/) (язык **C++**), в этот
репозиторий их код не копируем; в GitHub показывается только статистика — карточкой в
profile README.

## Как делать

1. Решай задачи на leetcode.com на **C++**.
2. Хочешь проверить локально — собери черновик во `/tmp` (`g++ -std=c++17 -Wall -Wextra
   solution.cpp -o /tmp/lc && /tmp/lc`), в репозиторий его не добавляй.
3. В `m0-cpp-min/notes.md` коротко: идея решения, сложность, где ошибся.

Достаточно **2–3 задач на этап M0** (6–9 за модуль). Не решай всё подряд — лучше по одной
задаче на тему этапа.

## Карточка статистики (по завершении M0)

Карточка в profile README GitHub (`romauov/romauov/README.md`) с видимым языком C++ — для
`github-readme-leetcode-stats`, у которого есть секция `languages` (задачи, решённые на C++).
Публичный демо-инстанс отдаёт только автора, поэтому нужен свой бесплатный деплой:

1. Fork репозитория `blackscythe123/github-readme-leetcode-stats` в `romauov`.
2. Vercel (вход через GitHub) → Add New → Project → Import форк, Framework Preset `Other`;
   Environment Variable `LEETCODE_USERNAME = romauov` → Deploy.
3. Проверить `https://<проект>.vercel.app/api/card?theme=github-dark&sections=profile,solved,languages`
   — должны быть `romauov`, решённые задачи и чип `C++`.
4. В profile README вместо старой карточки:

```md
[![LeetCode Stats](https://<проект>.vercel.app/api/card?theme=github-dark&sections=profile,solved,languages)](https://leetcode.com/romauov/)
```

## Подборка по этапам M0

### Этап 1 — основы (массивы, циклы, строки)

| # | Задача | Тема |
|---|---|---|
| [1](https://leetcode.com/problems/two-sum/) | Two Sum | массив, циклы, `vector` |
| [26](https://leetcode.com/problems/remove-duplicates-from-sorted-array/) | Remove Duplicates from Sorted Array | массив, два указателя (индексы) |
| [121](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) | Best Time to Buy and Sell Stock | один проход, минимум/максимум |
| [125](https://leetcode.com/problems/valid-palindrome/) | Valid Palindrome | строка, два индекса |
| [344](https://leetcode.com/problems/reverse-string/) | Reverse String | строка/массив, обмен |

### Этап 2 — указатели, ссылки, память

| # | Задача | Тема |
|---|---|---|
| [27](https://leetcode.com/problems/remove-element/) | Remove Element | массив, `int&`/индексы |
| [88](https://leetcode.com/problems/merge-sorted-array/) | Merge Sorted Array | два указателя, слияние с конца |
| [283](https://leetcode.com/problems/move-zeroes/) | Move Zeroes | два указателя, in-place |
| [977](https://leetcode.com/problems/squares-of-a-sorted-array/) | Squares of a Sorted Array | два указателя, `vector` |
| [189](https://leetcode.com/problems/rotate-array/) | Rotate Array | массив, `%`, обмен |
| [21](https://leetcode.com/problems/merge-two-sorted-lists/) | Merge Two Sorted Lists | `struct ListNode`, указатели, `new`/`delete` (по желанию) |
| [206](https://leetcode.com/problems/reverse-linked-list/) | Reverse Linked List | указатели, перестановка ссылок (по желанию) |

### Этап 3 — функции, строки, сборка

| # | Задача | Тема |
|---|---|---|
| [14](https://leetcode.com/problems/longest-common-prefix/) | Longest Common Prefix | строки, цикл по символам |
| [28](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/) | Find the Index of the First Occurrence in a String | строки, вложенный цикл |
| [58](https://leetcode.com/problems/length-of-last-word/) | Length of Last Word | строка, проход с конца |
| [66](https://leetcode.com/problems/plus-one/) | Plus One | `vector<int>`, перенос разряда |
| [67](https://leetcode.com/problems/add-binary/) | Add Binary | строки, сложение с переносом |
| [238](https://leetcode.com/problems/product-of-array-except-self/) | Product of Array Except Self | массив, префикс/суффикс |
| [48](https://leetcode.com/problems/rotate-image/) | Rotate Image | 2D-массив, in-place (после `vector<vector<int>>`) |
| [867](https://leetcode.com/problems/transpose-matrix/) | Transpose Matrix | 2D-массив, индексация |

## Связь с курсом

- `vector`, циклы, строки из этапа 1 → M1 (тензоры — те же массивы чисел).
- указатели, ссылки, `new`/`delete` из этапа 2 → M3 (`cudaMalloc`/`cudaFree`, индексация ядер).
- сборка локального черновика из этапа 3 → M2/M3 (CMake и проекты из нескольких файлов).

Если хочется большего: **NeetCode 150** (тот же LeetCode, подборка по темам) и **Exercism C++**
(упражнения с локальным тестированием). Но обязательный минимум — задачи из таблиц выше по
2–3 на этап.
