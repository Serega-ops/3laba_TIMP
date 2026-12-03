# Лабораторная работа №3: Модульное тестирование

## Структура проекта

- `modeAlphaCipher.h / .cpp` — реализация шифра Гронсфельда.
- `modeBetaCipher.h / .cpp` — реализация шифра маршрутной перестановки.
- `testAlpha.cpp` — тесты для шифра Гронсфельда (22 теста).
- `testBeta.cpp` — тесты для маршрутной перестановки (15 тестов).

## Сборка и запуск

```bash
# Компиляция тестов для шифра Гронсфельда
g++ -std=c++11 -o testAlpha testAlpha.cpp modeAlphaCipher.cpp

# Компиляция тестов для маршрутной перестановки
g++ -std=c++11 -o testBeta testBeta.cpp modeBetaCipher.cpp

# Запуск тестов
./testAlpha
./testBeta
