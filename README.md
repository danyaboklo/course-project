# Система моделирования генетических конструкций

Учебный проект на C++ и Java: создание компонентов, проверка связей и условное моделирование генетических конструкций. Приложение не предназначено для биологических экспериментов.

**Автор:** Бокло Д.А., ПИ-53.

## Интерфейсы и исключения (ЛР5)

- `IActivatable` (C++) / `Activatable` (Java) — общий контракт активации гена и промотора. Терминатор его не реализует.
- `ISimulationMode` / `SimulationMode` — краткий и подробный режимы условной симуляции. `GeneticConstruction` позволяет менять режим во время работы.
- Проверка типа через `dynamic_cast` / `instanceof`, раннее и позднее связывание; в Java также сортировка генов через `Comparable`.
- Нарушения правил (некорректная строка ДНК, пустое имя, недоступный ген или режим) вызывают исключения предметной области. Обычная проверка и поиск фрагмента возвращают `bool` / `boolean`. Модель использует RAII в C++ и `finally` в Java.

## C++

C++17, GCC / Clang / MSVC. Сборка через CMake (3.15+):

```bash
git switch lab-05-cpp
cmake -S . -B build
cmake --build build --config Debug
```

Запуск: `./build/lab5` (Linux), `./build/Debug/lab5.exe` (Visual Studio) или `./build/lab5.exe` (MinGW).

Без CMake, в Git Bash / Linux:

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude main.cpp src/*.cpp -o build/lab5
./build/lab5
```

Тесты C++ (ЛР3–ЛР5):

```bash
for lab in 3 4 5; do
    g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude tests/lab${lab}_cpp.cpp src/*.cpp -o build/lab${lab}_cpp_test &&
        ./build/lab${lab}_cpp_test || break
done
```

## Java

JDK 21. Из корня репозитория:

```bash
git switch lab-05-java
javac -encoding UTF-8 -Xlint:all -Werror -d out java/src/*.java
java -cp out Main
```

Тесты (ЛР3–ЛР5):

```bash
javac -encoding UTF-8 -Xlint:all -Werror -d out java/src/*.java tests/Lab3JavaTest.java tests/Lab4JavaTest.java tests/Lab5JavaTest.java
java -cp out Lab3JavaTest
java -cp out Lab4JavaTest
java -cp out Lab5JavaTest
```

Журнал моделирования сохраняется в `out/simulation.log`. Результаты сборки и журнал не входят в Git.

## Файлы

`include/`, `src/`, `main.cpp` — C++; `java/src/` — Java; `tests/` — проверки.
