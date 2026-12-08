#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cstddef>

class DynamicArray {
public:
    explicit DynamicArray(std::size_t size = 0);
    DynamicArray(const DynamicArray& other);
    DynamicArray(DynamicArray&& other) noexcept;
    DynamicArray& operator=(const DynamicArray& other);
    DynamicArray& operator=(DynamicArray&& other) noexcept;
    ~DynamicArray();

    std::size_t size() const noexcept;
    void print() const;
    void set(std::size_t index, int value);
    int get(std::size_t index) const;
    void push_back(int value);
    void add(const DynamicArray& other);
    void subtract(const DynamicArray& other);

private:
    int* data_;
    std::size_t size_;

    static void validateValue(int value);
};

#endif

