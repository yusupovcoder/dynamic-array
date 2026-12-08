#include "DynamicArray.h"

#include <iostream>
#include <new>
#include <stdexcept>
#include <string>
#include <utility>

static void inspectByValue(DynamicArray<int> array, const char* label) {
    std::cout << label << ": function received size=" << array.size();
    if (array.size() != 0) {
        std::cout << ", storage=" << static_cast<const void*>(&array.get(0));
    }
    std::cout << '\n';
}

int main() {
    DynamicArray<int> values(3);
    values[0] = 10;
    values[1] = -5;
    values[2] = 20;

    DynamicArray<int> other(2);
    other[0] = 3;
    other[1] = 4;

    std::cout << "values = " << values << '\n';
    std::cout << "other = " << other << '\n';

    // Индексный оператор: чтение, запись и проверки.
    std::cout << "values[1] = " << static_cast<int>(values[1]) << '\n';
    values[1] = 6;
    std::cout << "After values[1] = 6: " << values << '\n';
    try {
        values[0] = 101;
    } catch (const std::invalid_argument& error) {
        std::cout << "Invalid value: " << error.what() << '\n';
    }
    try {
        (void)values[values.size()];
    } catch (const std::out_of_range& error) {
        std::cout << "Invalid index: " << error.what() << '\n';
    }

    // Сравнение массивов.
    DynamicArray<int> same(values);
    std::cout << "values == same: " << (values == same) << '\n';
    std::cout << "values != other: " << (values != other) << '\n';

    // Сложение и вычитание массива: отсутствующие элементы считаются нулями.
    values += other;
    std::cout << "After values += other: " << values << '\n';
    values -= other;
    std::cout << "After values -= other: " << values << '\n';

    // Сложение и вычитание скаляра.
    values += 2;
    std::cout << "After values += 2: " << values << '\n';
    values -= 2;
    std::cout << "After values -= 2: " << values << '\n';

    // Изменяемый итератор позволяет менять элементы.
    for (auto& value : values) {
        value += 1;
    }
    std::cout << "After for (auto& value : values): " << values << '\n';

    // Константный массив поддерживает чтение через range-for.
    const DynamicArray<int>& readOnly = values;
    std::cout << "Const iteration:";
    for (const auto& value : readOnly) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';

    // Сохранённые возможности предыдущих частей.
    DynamicArray<int> distanceReference(values);
    std::cout << "Euclidean distance = " << values.distanceTo(distanceReference) << '\n';
    values.push_back(7);
    std::cout << "After push_back(7): " << values << '\n';

    try {
        values.set(0, 101);
    } catch (const std::invalid_argument& error) {
        std::cout << "Invalid integer value: " << error.what() << '\n';
    }

    try {
        DynamicArray<int> wrongSize(1);
        (void)values.distanceTo(wrongSize);
    } catch (const std::invalid_argument& error) {
        std::cout << "Mismatched array sizes: " << error.what() << '\n';
    }

    DynamicArray<std::string> words(2);
    words.set(0, "dynamic");
    words.set(1, "array");
    std::cout << "words = " << words << '\n';
    try {
        (void)words.distanceTo(words);
    } catch (const std::bad_typeid& error) {
        std::cout << "Non-numeric distance: " << error.what() << '\n';
    }

    // Passing an lvalue by value makes a deep copy with separate storage.
    DynamicArray<int> copySource(2);
    copySource[0] = 11;
    copySource[1] = 12;
    std::cout << "Before copy: source storage="
              << static_cast<const void*>(&copySource.get(0)) << '\n';
    inspectByValue(copySource, "Copy");
    std::cout << "After copy: source size=" << copySource.size()
              << ", storage=" << static_cast<const void*>(&copySource.get(0))
              << '\n';

    // Self-assignment and chained assignment both preserve valid ownership.
    DynamicArray<int> assigned(1);
    assigned = copySource;
    assigned = assigned;
    DynamicArray<int> chainedA(0), chainedB(0);
    chainedA = chainedB = copySource;
    std::cout << "Copy assignment and self-assignment: "
              << (assigned == copySource && chainedA == copySource) << '\n';

    // Passing an rvalue transfers the same allocation; the source becomes empty.
    DynamicArray<int> moveSource(2);
    moveSource[0] = 21;
    moveSource[1] = 22;
    std::cout << "Before move: source storage="
              << static_cast<const void*>(&moveSource.get(0)) << '\n';
    inspectByValue(std::move(moveSource), "Move");
    std::cout << "After move: source size=" << moveSource.size() << '\n';

    // Move assignment releases the old target allocation and empties the source.
    DynamicArray<int> moveTarget(1);
    moveTarget[0] = 99;
    DynamicArray<int> assignmentSource(1);
    assignmentSource[0] = 42;
    moveTarget = std::move(assignmentSource);
    std::cout << "Move assignment result=" << moveTarget
              << ", source size=" << assignmentSource.size() << '\n';
    DynamicArray<int>& sameMoveTarget = moveTarget;
    moveTarget = std::move(sameMoveTarget);
    std::cout << "After self-move assignment: " << moveTarget << '\n';

    return 0;
}

