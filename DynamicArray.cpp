#include "DynamicArray.h"

#include <iostream>
#include <stdexcept>

DynamicArray::DynamicArray(std::size_t size)
    : data_(size == 0 ? nullptr : new int[size]{}), size_(size) {}

DynamicArray::DynamicArray(const DynamicArray& other)
    : data_(other.size_ == 0 ? nullptr : new int[other.size_]), size_(other.size_) {
    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

DynamicArray::DynamicArray(DynamicArray&& other) noexcept
    : data_(other.data_), size_(other.size_) {
    other.data_ = nullptr;
    other.size_ = 0;
}

DynamicArray& DynamicArray::operator=(const DynamicArray& other) {
    if (this == &other) {
        return *this;
    }
    int* replacement = other.size_ == 0 ? nullptr : new int[other.size_];
    for (std::size_t i = 0; i < other.size_; ++i) {
        replacement[i] = other.data_[i];
    }
    delete[] data_;
    data_ = replacement;
    size_ = other.size_;
    return *this;
}

DynamicArray& DynamicArray::operator=(DynamicArray&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    delete[] data_;
    data_ = other.data_;
    size_ = other.size_;
    other.data_ = nullptr;
    other.size_ = 0;
    return *this;
}

DynamicArray::~DynamicArray() {
    delete[] data_;
}

std::size_t DynamicArray::size() const noexcept {
    return size_;
}

void DynamicArray::print() const {
    std::cout << '{';
    for (std::size_t i = 0; i < size_; ++i) {
        if (i != 0) std::cout << ", ";
        std::cout << data_[i];
    }
    std::cout << '}';
}

void DynamicArray::validateValue(int value) {
    if (value < -100 || value > 100) {
        throw std::invalid_argument("Value must be in the range [-100, 100]");
    }
}

void DynamicArray::set(std::size_t index, int value) {
    if (index >= size_) {
        throw std::out_of_range("Array index is out of range");
    }
    validateValue(value);
    data_[index] = value;
}

int DynamicArray::get(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Array index is out of range");
    }
    return data_[index];
}

void DynamicArray::push_back(int value) {
    validateValue(value);
    int* replacement = new int[size_ + 1];
    for (std::size_t i = 0; i < size_; ++i) {
        replacement[i] = data_[i];
    }
    replacement[size_] = value;
    delete[] data_;
    data_ = replacement;
    ++size_;
}

void DynamicArray::add(const DynamicArray& other) {
    for (std::size_t i = 0; i < size_; ++i) {
        const int right = i < other.size_ ? other.data_[i] : 0;
        data_[i] += right;
    }
}

void DynamicArray::subtract(const DynamicArray& other) {
    for (std::size_t i = 0; i < size_; ++i) {
        const int right = i < other.size_ ? other.data_[i] : 0;
        data_[i] -= right;
    }
}
