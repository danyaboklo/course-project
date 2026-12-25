# Система моделирования генетических конструкций

Учебный проект на C++ и Java: создание компонентов, проверка связей и условное моделирование генетических конструкций. Приложение не предназначено для биологических экспериментов.

**Автор:** Бокло Д.А., ПИ-53.

## Каркас проекта (ЛР1)

- `include/` и `src/` — будущая модель предметной области.
- `java/` — место для реализации на Java.
- `tests/` — место для тестов.
- `main.cpp` — точка входа, пока выводит приветствие.
- `CMakeLists.txt` — сборка.

## C++

C++17, GCC / Clang / MSVC. Сборка через CMake (3.15+):

```bash
git switch lab-01
cmake -S . -B build
cmake --build build --config Debug
```

Запуск: `./build/lab2` (Linux), `./build/Debug/lab2.exe` (Visual Studio) или `./build/lab2.exe` (MinGW).

Без CMake, в Git Bash / Linux:

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude main.cpp src/*.cpp -o build/lab2
./build/lab2
```
