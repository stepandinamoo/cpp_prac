#include "DynamicArray.h"
#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    std::cout << "Демонстрация с целыми числами\n";
    DynamicArray<int> a(3);
    a.set(0, 10);
    a.set(1, -20);
    a.set(2, 30);
    std::cout << "Массив a: " << a << '\n';
    
    try { 
        a.set(0, 999); 
    } catch (const std::invalid_argument& e) {
        std::cout << "invalid_argument: " << e.what() << '\n';
    }

    DynamicArray<int> b(3);
    b.set(0, 1);
    b.set(1, 2); 
    b.set(2, 3);
    std::cout << "Массив b: " << b << '\n';
    std::cout << "Расстояние между a и b: " << a.distance(b) << "\n\n";


    std::cout << "Демонстрация с дробными числами\n";
    DynamicArray<double> d1(2);
    d1.set(0, 1.5); 
    d1.set(1, 2.5);
    std::cout << "Массив d1: " << d1 << '\n';
    std::cout << "Расстояние (d1 и d1): " << d1.distance(d1) << "\n\n";

    std::cout << "Демонстрация с нечисловым типом\n";
    DynamicArray<std::string> s1(2);
    s1.set(0, "Как");
    s1.set(1, "Дела");
    std::cout << "Массив строк: " << s1 << '\n';

    try {
        DynamicArray<std::string> s2(2);
        s2.set(0, "Hello"); 
        s2.set(1, "World");
        s1.distance(s2); 
    } catch (const std::bad_typeid& e) {
        std::cout << "bad_typeid\n";
    }

    try {
        DynamicArray<int> x(2);
        DynamicArray<int> y(3);
        x.distance(y);
    } catch (const std::invalid_argument& e) {
        std::cout << "invalid_argument: " << e.what() << '\n';
    }

    return 0;
}