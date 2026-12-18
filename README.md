# ЛР 2 — вариант 9: `a*b*bb`

Компактная реализация механического ε-НКА по Томпсону, детерминизации
методом подмножеств и минимизации уточнением разбиения. C90, 12→5→4 состояния.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
./build/isaev_regex --details
./build/isaev_regex aabbb
```

Таблицы, пути пяти слов и различающие слова — в [отчёте](docs/REPORT.md).
