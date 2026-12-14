# Лабораторная работа №5
**Вариант 5**

| Параметр | Значение |
|---|---|
| Тип данных | `Point` — координаты `x`, `y` (вещественные) |
| Ключ дерева | `(x, y)` |
| Сравнение ключей | Лексикографическое: сначала `x`, при равенстве — `y` |
| Критерий варианта | `x > 0`, `y > 0` |
| Второй критерий | `Allcriterion` — принимает все записи|

## Структура проекта
    OOP_Laba_5/
    ├── CMakeLists.txt
    ├── Point.h
    ├── Point.cpp
    ├── Tree.h
    ├── Tree.cpp
    ├── Selection.h
    ├── Selection.cpp
    ├── Criterion.h
    ├── My_criterion.h
    ├── My_criterion.cpp
    ├── All_criterion.h
    ├── All_criterion.cpp
    ├── main.cpp
    └── test_tree.cpp
