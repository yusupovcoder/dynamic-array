#include "DynamicArray.h"

#include <iostream>
#include <limits>
#include <new>
#include <stdexcept>
#include <string>

int main() {
    // Числовые массивы: вывод, расстояние и операции из предыдущих частей.
    DynamicArray<int> first(3);
    first.set(0, 1);
    first.set(1, 2);
    first.set(2, 3);

    DynamicArray<int> second(3);
    second.set(0, 4);
    second.set(1, 5);
    second.set(2, 6);

    std::cout << "first = " << first << '\n';
    std::cout << "second = " << second << '\n';
    std::cout << "Euclidean distance = " << first.distanceTo(second) << '\n';

    first.add(second);
    std::cout << "After add: " << first << '\n';
    first.subtract(second);
    first.push_back(7);
    std::cout << "After subtract and push_back: " << first << '\n';

    // Проверка диапазона для целочисленного массива.
    try {
        first.set(0, 101);
    } catch (const std::invalid_argument& error) {
        std::cout << "Invalid integer value: " << error.what() << '\n';
    }

    // Проверка выхода за границы массива.
    try {
        (void)first.get(first.size());
    } catch (const std::out_of_range& error) {
        std::cout << "Invalid index: " << error.what() << '\n';
    }

    // Проверка равенства размеров для расстояния.
    try {
        DynamicArray<int> shorter(2);
        (void)first.distanceTo(shorter);
    } catch (const std::invalid_argument& error) {
        std::cout << "Mismatched array sizes: " << error.what() << '\n';
    }

    // Нечисловой тип: хранение и вывод поддерживаются, расстояние запрещено.
    DynamicArray<std::string> words(2);
    words.set(0, "dynamic");
    words.set(1, "array");
    std::cout << "words = " << words << '\n';

    try {
        (void)words.distanceTo(words);
    } catch (const std::bad_typeid& error) {
        std::cout << "Distance is only defined for numeric arrays: "
                  << error.what() << '\n';
    }

    // Выделение слишком большого массива демонстрирует std::bad_alloc.
    try {
        const std::size_t impossibleSize = std::numeric_limits<std::size_t>::max();
        DynamicArray<int> impossible(impossibleSize);
        (void)impossible;
    } catch (const std::bad_alloc& error) {
        std::cout << "Allocation failed: " << error.what() << '\n';
    }

    return 0;
}
