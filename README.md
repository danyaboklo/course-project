# Система моделирования генетических конструкций

Учебный проект на C++ и Java: создание компонентов, проверка связей и условное моделирование генетических конструкций. Приложение не предназначено для биологических экспериментов.

**Автор:** Бокло Д.А., ПИ-53.

## Управление памятью (ЛР3)

Одна объектная модель, две реализации:

- `lab-03-cpp` — `unique_ptr`, `shared_ptr`, `weak_ptr`, RAII и передача владения.
- `lab-03-java` — ссылки на объекты, сборщик мусора, `AutoCloseable` и `try-with-resources`.

В C++ конструкция наблюдает внешний ген через `weak_ptr`. В Java она хранит обычную ссылку, а GC не гарантирует немедленное освобождение объекта. Правила проверки и сценарии из ЛР2 сохранены.

## C++

C++17, GCC / Clang / MSVC. Сборка через CMake (3.15+):

```bash
git switch lab-03-cpp
cmake -S . -B build
cmake --build build --config Debug
```

Запуск: `./build/lab2` (Linux), `./build/Debug/lab2.exe` (Visual Studio) или `./build/lab2.exe` (MinGW).

Без CMake, в Git Bash / Linux:

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude main.cpp src/*.cpp -o build/lab3
./build/lab3
```

Тесты C++:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude tests/lab3_cpp.cpp src/*.cpp -o build/lab3_cpp_test
./build/lab3_cpp_test
```

## Java

JDK 21. Из корня репозитория:

```bash
git switch lab-03-java
javac -encoding UTF-8 -Xlint:all -Werror -d out java/src/*.java
java -cp out Main
```

Тесты:

```bash
javac -encoding UTF-8 -Xlint:all -Werror -d out java/src/*.java tests/Lab3JavaTest.java
java -cp out Lab3JavaTest
```

Журнал моделирования сохраняется в `out/simulation.log`. Результаты сборки и журнал не входят в Git.

## Файлы

`include/`, `src/`, `main.cpp` — C++; `java/src/` — Java; `tests/` — проверки.
