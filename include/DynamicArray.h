#pragma once
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <iostream>
#include <cmath>
#include <typeinfo>
#include <utility>

template <typename T>
class DynamicArray {
private:
    T* data;
    int size;

    class Proxy {
    private:
        DynamicArray& arr;
        int index;
    public:
        Proxy(DynamicArray& a, int i) : arr(a), index(i) {
            if (index < 0 || index >= arr.size){
                throw std::out_of_range("Index out of range");
            }
        }
        Proxy& operator=(const T& value) {
            arr.set(index, value);
            return *this;
        }
        operator T() const {
            return arr.get(index);
        }
    };

public:
    explicit DynamicArray(int n) : size(n) {
        if (n < 0) throw std::invalid_argument("Size cannot be negative");
        data = (n > 0) ? new T[n]() : nullptr;
    }

    ~DynamicArray() {
        delete[] data;
    }

    DynamicArray(const DynamicArray& other) : size(other.size) {
        if (size > 0) {
            data = new T[size];
            for (int i = 0; i < size; ++i){
                data[i] = other.data[i];
            }
        } else {
            data = nullptr;
        }
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) {
            return *this;
        }
        delete[] data;
        size = other.size;
        if (size > 0) {
            data = new T[size];
            for (int i = 0; i < size; ++i){
                data[i] = other.data[i];
            }
        } else {
            data = nullptr;
        }
        return *this;
    }

    DynamicArray(DynamicArray&& other) noexcept : data(other.data), size(other.size) {
        other.data = nullptr;
        other.size = 0;
    }

    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        delete[] data;
        data = other.data;
        size = other.size;
        other.data = nullptr;
        other.size = 0;
        return *this;
    }

    int getSize() const {
        return size;
    }

    void set(int index, T value) {
        if (index < 0 || index >= size){
            throw std::out_of_range("Index out of range");
        }
        if constexpr (std::is_integral_v<T>) {
            if (value < -100 || value > 100){
                throw std::invalid_argument("Value must be in [-100, 100]");
            }
        }
        data[index] = value;
    }

    T get(int index) const {
        if (index < 0 || index >= size){
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    void push_back(T value) {
        if constexpr (std::is_integral_v<T>) {
            if (value < -100 || value > 100){
                throw std::invalid_argument("Value must be in [-100, 100]");
            }
        }
        T* newData = new T[size + 1];
        for (int i = 0; i < size; ++i){
            newData[i] = data[i];
        }
        newData[size] = value;
        delete[] data;
        data = newData;
        ++size;
    }

    void add(const DynamicArray& other) {
        if constexpr (std::is_arithmetic_v<T>) {
            int n = (size < other.size) ? size : other.size;
            for (int i = 0; i < n; ++i) {
                set(i, data[i] + other.data[i]);
            }
        }
    }

    void subtract(const DynamicArray& other) {
        if constexpr (std::is_arithmetic_v<T>) {
            int n = (size < other.size) ? size : other.size;
            for (int i = 0; i < n; ++i) {
                set(i, data[i] - other.data[i]);
            }
        }
    }

    double distance(const DynamicArray& other) const {
        if (size != other.size) {
            throw std::invalid_argument("Sizes must be equal");
        }
        if constexpr (std::is_arithmetic_v<T>) {
            double sum = 0.0;
            for (int i = 0; i < size; ++i) {
                double diff = static_cast<double>(data[i] - other.data[i]);
                sum += diff * diff;
            }
            return std::sqrt(sum);
        } else {
            throw std::bad_typeid();
        }
    }

    Proxy operator[](int index) {
        return Proxy(*this, index);
    }

    T operator[](int index) const {
        return get(index);
    }

    bool operator==(const DynamicArray& other) const {
        if (size != other.size){
              return false;
        }
        for (int i = 0; i < size; ++i) {
            if (data[i] != other.data[i]){
                return false;
            }
        }
        return true;
    }

    bool operator!=(const DynamicArray& other) const {
        return !(*this == other);
    }

    DynamicArray& operator+=(const DynamicArray& other) {
        add(other);
        return *this;
    }

    DynamicArray& operator-=(const DynamicArray& other) {
        subtract(other);
        return *this;
    }

    DynamicArray& operator+=(const T& scalar) {
        if constexpr (std::is_arithmetic_v<T>) {
            for (int i = 0; i < size; ++i) {
                set(i, data[i] + scalar);
           }
        }
        return *this;
    }

    DynamicArray& operator-=(const T& scalar) {
        if constexpr (std::is_arithmetic_v<T>) {
            for (int i = 0; i < size; ++i) {
                set(i, data[i] - scalar);
            }
        }
        return *this;
    }

    T* begin() { return data; }
    T* end() { return data + size; }
    const T* begin() const { return data; }
    const T* end() const { return data + size; }

    friend std::ostream& operator<<(std::ostream& os, const DynamicArray& arr) {
        os << "[ ";
        for (int i = 0; i < arr.size; ++i) {
            os << arr.data[i] << ' ';
        }
        os << "]";
        return os;
    }
};