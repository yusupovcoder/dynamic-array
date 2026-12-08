#include "DynamicArray.h"

#include <iostream>
#include <limits>
#include <new>
#include <stdexcept>

int main() {
    // Задание 1: конструктор, сеттер, геттер, вывод и деструктор.
    DynamicArray first(3);
    first.set(0, 10);
    first.set(1, -5);
    first.set(2, 20);
    std::cout << "Исходный массив: ";
    first.print();
    std::cout << "\nfirst[1] = " << first.get(1) << "\n";

    // Задание 2: конструктор копирования создаёт независимую копию.
    DynamicArray copied(first);
    copied.set(0, 99);
    std::cout << "Копия после изменения: ";
    copied.print();
    std::cout << "\nОригинал не изменился: ";
    first.print();
    std::cout << '\n';

    // Задание 3: добавление значения в конец массива.
    first.push_back(7);
    std::cout << "После push_back(7), размер " << first.size() << ": ";
    first.print();
    std::cout << '\n';

    // Задание 4: сложение и вычитание массивов разного размера.
    DynamicArray other(2);
    other.set(0, 3);
    other.set(1, 4);
    first.add(other);
    std::cout << "После поэлементного сложения: ";
    first.print();
    std::cout << '\n';
    first.subtract(other);
    std::cout << "После поэлементного вычитания: ";
    first.print();
    std::cout << '\n';

    // std::invalid_argument: значение вне диапазона [-100, 100].
    try {
        first.set(0, 101);
    } catch (const std::invalid_argument& error) {
        std::cout << "Проверка значения: " << error.what() << '\n';
    }

    // std::out_of_range: индекс за границами массива.
    try {
        (void)first.get(first.size());
    } catch (const std::out_of_range& error) {
        std::cout << "Проверка индекса: " << error.what() << '\n';
    }

    // std::bad_alloc: слишком большой размер не может быть выделен.
    try {
        const std::size_t impossibleSize = std::numeric_limits<std::size_t>::max();
        DynamicArray impossible(impossibleSize);
        (void)impossible;
    } catch (const std::bad_alloc& error) {
        std::cout << "Проверка выделения памяти: " << error.what() << '\n';
    }

    return 0;
}
