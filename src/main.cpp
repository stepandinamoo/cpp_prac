#include "DynamicArray.h"
#include <iostream>
#include <stdexcept>

int main() {
    std::cout << "Задание 1:\n";
    DynamicArray a(3);
    a.set(0, 10);
    a.set(1, -20);
    a.set(2, 30);
    a.print();
    std::cout << "a[1] = " << a.get(1) << '\n';
    
    try { 
            a.set(5, 1);
    }   catch (const std::out_of_range& e) {
            std::cout << "out_of_range: " << e.what() << '\n';
    }
    
    try {
            a.set(0, 999); 
    }   catch (const std::invalid_argument& e) {
            std::cout << "invalid_argument: " << e.what() << '\n'; 
    }
    
    try {
            a.get(99); 
    }   catch (const std::out_of_range& e) { 
            std::cout << "out_of_range: " << e.what() << '\n';
    }

    std::cout << "\nЗадание 2:\n";
    DynamicArray b = a;   
    b.set(0, 100);
    std::cout << "a: "; a.print();
    std::cout << "b: "; b.print();   

    std::cout << "\nЗадание 2 (Демонстрация исключений):\n";
    try {
        size_t impossible_size = 1000000000000000000ULL; 
        int* test_ptr = new int[impossible_size]; 
        delete[] test_ptr;
    } catch (const std::bad_alloc& e) {
        std::cout << "bad_alloc: " << e.what() << '\n';
    }

    std::cout << "\nЗадание 3:\n";
    DynamicArray c(2);
    c.set(0, 1);
    c.set(1, 2);
    c.push_back(3);
    c.push_back(-4);
    c.print();

    std::cout << "\nЗадание 4:\n";
    DynamicArray x(4); x.set(0, 1); x.set(1, 2); x.set(2, 3); x.set(3, 4);
    DynamicArray y(2); y.set(0, 10); y.set(1, 20);

    std::cout << "x: "; x.print();
    std::cout << "y: "; y.print();

    x.add(y);
    std::cout << "x.add(y): "; x.print();

    x.subtract(y);
    std::cout << "x.subtract(y): "; x.print(); 

    return 0;
}