#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cmath>
#include <cstddef>
#include <memory>
#include <ostream>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <utility>

template <typename T>
class DynamicArray {
public:
    class Reference {
    public:
        Reference(DynamicArray& array, std::size_t index) noexcept
            : array_(array), index_(index) {}

        operator T() const {
            return array_.get(index_);
        }

        Reference& operator=(const T& value) {
            array_.set(index_, value);
            return *this;
        }

        Reference& operator=(const Reference& other) {
            return *this = static_cast<T>(other);
        }

    private:
        DynamicArray& array_;
        std::size_t index_;
    };

    explicit DynamicArray(std::size_t size = 0)
        : data_(size == 0 ? nullptr : new T[size]{}), size_(size) {}

    // Rule of five: copy construction allocates independent storage.
    DynamicArray(const DynamicArray& other)
        : data_(nullptr), size_(other.size_) {
        if (size_ == 0) {
            return;
        }
        std::unique_ptr<T[]> copy(new T[size_]);
        for (std::size_t i = 0; i < size_; ++i) {
            copy[i] = other.data_[i];
        }
        data_ = copy.release();
    }

    // Transfer ownership and leave the source empty and safely destructible.
    DynamicArray(DynamicArray&& other) noexcept
        : data_(other.data_), size_(other.size_) {
        other.data_ = nullptr;
        other.size_ = 0;
    }

    // Deep-copy assignment is safe for self-assignment and allocation failures.
    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) {
            return *this;
        }
        std::unique_ptr<T[]> replacement(
            other.size_ == 0 ? nullptr : new T[other.size_]);
        for (std::size_t i = 0; i < other.size_; ++i) {
            replacement[i] = other.data_[i];
        }
        delete[] data_;
        data_ = replacement.release();
        size_ = other.size_;
        return *this;
    }

    // Release current storage, then transfer ownership; self-move is harmless.
    DynamicArray& operator=(DynamicArray&& other) noexcept {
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

    // The sole owner releases its allocation exactly once.
    ~DynamicArray() {
        delete[] data_;
    }

    std::size_t size() const noexcept {
        return size_;
    }

    void set(std::size_t index, const T& value) {
        checkIndex(index);
        validateValue(value);
        data_[index] = value;
    }

    const T& get(std::size_t index) const {
        checkIndex(index);
        return data_[index];
    }

    T& get(std::size_t index) {
        checkIndex(index);
        return data_[index];
    }

    Reference operator[](std::size_t index) {
        checkIndex(index);
        return Reference(*this, index);
    }

    const T& operator[](std::size_t index) const {
        checkIndex(index);
        return data_[index];
    }

    void push_back(const T& value) {
        validateValue(value);
        std::unique_ptr<T[]> replacement(new T[size_ + 1]);
        for (std::size_t i = 0; i < size_; ++i) {
            replacement[i] = data_[i];
        }
        replacement[size_] = value;
        delete[] data_;
        data_ = replacement.release();
        ++size_;
    }

    void add(const DynamicArray& other) {
        for (std::size_t i = 0; i < size_; ++i) {
            const T right = i < other.size_ ? other.data_[i] : T{};
            set(i, data_[i] + right);
        }
    }

    void subtract(const DynamicArray& other) {
        for (std::size_t i = 0; i < size_; ++i) {
            const T right = i < other.size_ ? other.data_[i] : T{};
            set(i, data_[i] - right);
        }
    }

    DynamicArray& operator+=(const DynamicArray& other) {
        for (std::size_t i = 0; i < size_; ++i) {
            const T right = i < other.size_ ? other.data_[i] : T{};
            set(i, data_[i] + right);
        }
        return *this;
    }

    DynamicArray& operator-=(const DynamicArray& other) {
        for (std::size_t i = 0; i < size_; ++i) {
            const T right = i < other.size_ ? other.data_[i] : T{};
            set(i, data_[i] - right);
        }
        return *this;
    }

    DynamicArray& operator+=(const T& scalar) {
        for (std::size_t i = 0; i < size_; ++i) {
            set(i, data_[i] + scalar);
        }
        return *this;
    }

    DynamicArray& operator-=(const T& scalar) {
        for (std::size_t i = 0; i < size_; ++i) {
            set(i, data_[i] - scalar);
        }
        return *this;
    }

    bool operator==(const DynamicArray& other) const {
        if (size_ != other.size_) {
            return false;
        }
        for (std::size_t i = 0; i < size_; ++i) {
            if (!(data_[i] == other.data_[i])) {
                return false;
            }
        }
        return true;
    }

    bool operator!=(const DynamicArray& other) const {
        return !(*this == other);
    }

    T* begin() noexcept {
        return data_;
    }

    T* end() noexcept {
        return data_ == nullptr ? nullptr : data_ + size_;
    }

    const T* begin() const noexcept {
        return data_;
    }

    const T* end() const noexcept {
        return data_ == nullptr ? nullptr : data_ + size_;
    }

    const T* cbegin() const noexcept {
        return begin();
    }

    const T* cend() const noexcept {
        return end();
    }

    long double distanceTo(const DynamicArray& other) const {
        if (size_ != other.size_) {
            throw std::invalid_argument("Arrays must have the same size");
        }
        if constexpr (std::is_arithmetic_v<T>) {
            long double sumOfSquares = 0;
            for (std::size_t i = 0; i < size_; ++i) {
                const long double difference =
                    static_cast<long double>(data_[i]) -
                    static_cast<long double>(other.data_[i]);
                sumOfSquares += difference * difference;
            }
            return std::sqrt(sumOfSquares);
        } else {
            throw std::bad_typeid();
        }
    }

private:
    T* data_;
    std::size_t size_;

    void checkIndex(std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Array index is out of range");
        }
    }

    static void validateValue(const T& value) {
        if constexpr (std::is_integral_v<T>) {
            bool invalid = false;
            if constexpr (std::is_signed_v<T>) {
                invalid = value < static_cast<T>(-100) ||
                          value > static_cast<T>(100);
            } else {
                invalid = value > static_cast<T>(100);
            }
            if (invalid) {
                throw std::invalid_argument(
                    "Integer value must be in the range [-100, 100]");
            }
        }
    }
};

template <typename T>
std::ostream& operator<<(std::ostream& output, const DynamicArray<T>& array) {
    output << '{';
    for (std::size_t i = 0; i < array.size(); ++i) {
        if (i != 0) {
            output << ", ";
        }
        output << array.get(i);
    }
    return output << '}';
}

#endif
