#include "DynamicArray.h"

#include <iostream>
#include <stdexcept>

int main() {
    try {
        // Задание 1: конструктор, сеттер, геттер, вывод и деструктор.
        DynamicArray first(3);
        first.set(0, 10);
        first.set(1, -5);
        first.set(2, 20);
        std::cout << "Исходный массив: ";
        first.print();
        std::cout << "\nfirst[1] = " << first.get(1) << "\n";

        // Задание 2: копия владеет отдельной памятью.
        DynamicArray copied(first);
        copied.set(0, 99);
        std::cout << "Копия после изменения: ";
        copied.print();
        std::cout << "\nОригинал не изменился: ";
        first.print();
        std::cout << '\n';

        // Задание 3: добавление в конец с увеличением размера.
        first.push_back(7);
        std::cout << "После push_back(7), размер " << first.size() << ": ";
        first.print();
        std::cout << '\n';

        // Задание 4: массивы разной длины; отсутствующие элементы равны нулю.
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

        // Демонстрация проверок.
        try {
            first.set(0, 101);
        } catch (const std::out_of_range& error) {
            std::cout << "Проверка значения: " << error.what() << '\n';
        }
        try {
            (void)first.get(first.size());
        } catch (const std::out_of_range& error) {
            std::cout << "Проверка индекса: " << error.what() << '\n';
        }
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}

