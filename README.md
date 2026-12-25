# Система моделирования генетических конструкций

Учебный проект на C++ и Java: создание компонентов, проверка связей и условное моделирование генетических конструкций. Приложение не предназначено для биологических экспериментов.

**Автор:** Бокло Д.А., ПИ-53.

## Наследование и полиморфизм (ЛР4)

`BaseDnaComponent` хранит имя и последовательность. От него наследуются `Gene`, `Promoter` и `Terminator` (final). Компоненты можно обрабатывать через общий базовый тип.

- **C++:** виртуальный деструктор, правило пяти, глубокая копия, поверхностная копия по запросу, `Clone()`, перемещение и умные указатели.
- **Java:** абстрактный класс, переопределение, копирование, `equals()` и `hashCode()`. Гены сравниваются по типу, имени и последовательности.

`GeneticConstruction` пока работает с одним геном. Это проверка модели и демонстрация ООП, а не биологический расчёт.

## C++

C++17, GCC / Clang / MSVC. Сборка через CMake (3.15+):

```bash
git switch lab-04-cpp
cmake -S . -B build
cmake --build build --config Debug
```

Запуск: `./build/lab4` (Linux), `./build/Debug/lab4.exe` (Visual Studio) или `./build/lab4.exe` (MinGW).

Без CMake, в Git Bash / Linux:

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude main.cpp src/*.cpp -o build/lab4
./build/lab4
```

Тесты C++:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude tests/lab3_cpp.cpp src/*.cpp -o build/lab3_cpp_test
./build/lab3_cpp_test
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude tests/lab4_cpp.cpp src/*.cpp -o build/lab4_cpp_test
./build/lab4_cpp_test
```

## Java

JDK 21. Из корня репозитория:

```bash
git switch lab-04-java
javac -encoding UTF-8 -Xlint:all -Werror -d out java/src/*.java
java -cp out Main
```

Тесты:

```bash
javac -encoding UTF-8 -Xlint:all -Werror -d out java/src/*.java tests/Lab3JavaTest.java tests/Lab4JavaTest.java
java -cp out Lab3JavaTest
java -cp out Lab4JavaTest
```

Журнал моделирования сохраняется в `out/simulation.log`. Результаты сборки и журнал не входят в Git.

## Файлы

`include/`, `src/`, `main.cpp` — C++; `java/src/` — Java; `tests/` — проверки.
