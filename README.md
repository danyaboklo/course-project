# Система моделирования генетических конструкций

Учебный проект на C++ и Java: создание компонентов, проверка связей и условное моделирование. Не предназначен для реальных биологических экспериментов.

**Автор:** Бокло Д.А., ПИ-53.

## Модель

- `DnaSequence`, `BaseDnaComponent`, `Gene`, `Promoter`, `Terminator` — последовательность и наследуемые компоненты.
- `GeneticConstruction`, интерфейсы активации и режимов моделирования — полиморфизм и проверка правил через исключения.
- `SequenceLength` — сравнение и сложение длин строк; в C++ операторы, в Java методы.
- `Percentage` / `ModelStatistics.percentage` — расчёт доли в процентах с ограничением числовых типов.
- `ComponentCatalog` — типизированное хранилище активируемых компонентов; перенос в общий каталог без приведения типов.

## C++

C++20, GCC / Clang / MSVC. Из корня репозитория:

```bash
git switch lab-06-cpp
cmake -S . -B build
cmake --build build --config Debug
```

Запуск: `./build/lab6` (Linux), `./build/Debug/lab6.exe` (Visual Studio) или `./build/lab6.exe` (MinGW).

Без CMake, в Git Bash / Linux:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic -Werror -Iinclude main.cpp src/*.cpp -o build/lab6
./build/lab6
```

Тесты (ЛР3–ЛР6):

```bash
for lab in 3 4 5 6; do
    g++ -std=c++20 -Wall -Wextra -Wpedantic -Werror -Iinclude tests/lab${lab}_cpp.cpp src/*.cpp -o build/lab${lab}_cpp_test &&
        ./build/lab${lab}_cpp_test || break
done
```

В `main.cpp` закомментированы примеры неподходящих типов для `Percentage` и `ComponentCatalog`: если раскомментировать каждый по отдельности, компилятор отклонит вызов из-за концепта.

## Java

JDK 21. Из корня репозитория:

```bash
git switch lab-06-java
javac -encoding UTF-8 -Xlint:all -Werror -d out java/src/*.java
java -cp out Main
```

Тесты (ЛР3–ЛР6):

```bash
javac -encoding UTF-8 -Xlint:all -Werror -d out java/src/*.java tests/Lab*JavaTest.java
java -cp out Lab3JavaTest
java -cp out Lab4JavaTest
java -cp out Lab5JavaTest
java -cp out Lab6JavaTest
```

Журнал сохраняется в `out/simulation.log`. Результаты сборки и журнал не входят в Git.

## Файлы

`include/`, `src/`, `main.cpp` — C++; `java/src/` — Java; `tests/` — проверки.
