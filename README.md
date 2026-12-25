# Система моделирования генетических конструкций

Учебный проект на C++ и Java: создание компонентов, проверка связей и условное моделирование. Не предназначен для реальных биологических экспериментов.

**Автор:** Бокло Д.А., ПИ-53.

## Модель

- `DnaSequence`, `BaseDnaComponent`, `Gene`, `Promoter`, `Terminator` — последовательность и её компоненты.
- `GeneticConstruction`, интерфейсы активации и режимов моделирования — полиморфизм, проверки через исключения.
- `SequenceLength`, `Percentage` / `ModelStatistics`, `ComponentCatalog` — операции со значениями и типизированные каталоги.
- `ComponentRegistry` — полиморфная коллекция, поиск, сортировка, снимки и статистика с STL / Stream API.
- `AnalysisResult`, `SummaryFormatter` — варианты результатов и смена форматирования через лямбды.
- `CollectionsDemo` — демонстрация контейнеров, алгоритмов, представлений и захвата переменных.

## C++

C++20, GCC / Clang / MSVC. Из корня репозитория:

```bash
git switch lab-07-cpp
cmake -S . -B build
cmake --build build --config Debug
```

Запуск: `./build/lab7` (Linux), `./build/Debug/lab7.exe` (Visual Studio) или `./build/lab7.exe` (MinGW).

Без CMake, в Git Bash / Linux:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic -Werror -Iinclude main.cpp src/*.cpp -o build/lab7
./build/lab7
```

Тесты (ЛР3–ЛР7):

```bash
for lab in 3 4 5 6 7; do
    g++ -std=c++20 -Wall -Wextra -Wpedantic -Werror -Iinclude tests/lab${lab}_cpp.cpp src/*.cpp -o build/lab${lab}_cpp_test &&
        ./build/lab${lab}_cpp_test || break
done
```

## Java

JDK 21 (включая pattern matching для `switch`). Из корня:

```bash
git switch lab-07-java
javac -encoding UTF-8 -Xlint:all -Werror -d out java/src/*.java
java -cp out Main
```

Тесты (ЛР3–ЛР7):

```bash
javac -encoding UTF-8 -Xlint:all -Werror -d out java/src/*.java tests/Lab*JavaTest.java
for lab in 3 4 5 6 7; do
    java -cp out Lab${lab}JavaTest || break
done
```

В `CollectionsDemo.java` закомментировано изменение захваченной локальной переменной: после раскомментирования компилятор отклонит лямбду.

Журнал сохраняется в `out/simulation.log`. Результаты сборки и журнал не входят в Git.

## Файлы

`include/`, `src/`, `main.cpp` — C++; `java/src/` — Java; `tests/` — проверки.
