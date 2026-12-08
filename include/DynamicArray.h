#pragma once
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <iostream>
#include <cmath>
#include <typeinfo>

template <typename T>
class DynamicArray {
private:
    T* data;
    int size;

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
            for (int i = 0; i < size; ++i) data[i] = other.data[i];
        } else {
            data = nullptr;
        }
    }

    int getSize() const { return size; }

    void set(int index, T value) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index out of range");
        if constexpr (std::is_integral_v<T>) {
            if (value < -100 || value > 100)
                throw std::invalid_argument("Value must be in [-100, 100]");
        }
        data[index] = value;
    }

    T get(int index) const {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index out of range");
        return data[index];
    }

    void push_back(T value) {
        if constexpr (std::is_integral_v<T>) {
            if (value < -100 || value > 100)
                throw std::invalid_argument("Value must be in [-100, 100]");
        }

        T* newData = new T[size + 1];
        for (int i = 0; i < size; ++i) newData[i] = data[i];
        newData[size] = value;

        delete[] data;
        data = newData;
        ++size;
    }

    void add(const DynamicArray& other) {
        if constexpr (std::is_arithmetic_v<T>) {
            int n = (size < other.size) ? size : other.size;
            for (int i = 0; i < n; ++i) {
                data[i] = data[i] + other.data[i];
            }
        }
    }

    void subtract(const DynamicArray& other) {
        if constexpr (std::is_arithmetic_v<T>) {
            int n = (size < other.size) ? size : other.size;
            for (int i = 0; i < n; ++i) {
                data[i] = data[i] - other.data[i];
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
    friend std::ostream& operator<<(std::ostream& os, const DynamicArray& arr) {
        os << "[ ";
        for (int i = 0; i < arr.size; ++i){
            os << arr.data[i] << ' ';
        }
        os << "]";
        return os;
    }
};