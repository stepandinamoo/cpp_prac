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

    std::cout << "\nЧасть 4: операторы\n";

    std::cout << "\noperator[]\n";
    DynamicArray<int> arr(3);
    arr.set(0, 10);
    arr.set(1, 20);
    arr.set(2, 30);
    std::cout << "arr = " << arr << '\n';
    std::cout << "arr[0] (чтение) = " << arr[0] << '\n';
    arr[1] = 25;
    std::cout << "arr[1] = 25: " << arr << '\n';

    try {
        std::cout << arr[5] << '\n';
    } catch (const std::out_of_range& e) {
        std::cout << "out_of_range (arr[5]): " << e.what() << '\n';
    }

    try {
        arr[1] = 500;
    } catch (const std::invalid_argument& e) {
        std::cout << "invalid_argument (arr[1] = 500): " << e.what() << '\n';
    }

    const DynamicArray<int>& arr_cref = arr;
    std::cout << "const-чтение arr_cref[0] = " << arr_cref[0] << '\n';

    std::cout << "\noperator== и operator!=\n";
    DynamicArray<int> c(3);
    c.set(0, 10);
    c.set(1, 25);
    c.set(2, 30);
    std::cout << "arr = " << arr << ", c = " << c << '\n';
    std::cout << "arr == c: " << (arr == c) << '\n';
    std::cout << "arr != c: " << (arr != c) << '\n';

    DynamicArray<int> d(3);
    d.set(0, 1);
    d.set(1, 2);
    d.set(2, 3);
    std::cout << "d = " << d << '\n';
    std::cout << "arr == d: " << (arr == d) << '\n';
    std::cout << "arr != d: " << (arr != d) << '\n';

    DynamicArray<int> d2(2);
    d2.set(0, 10);
    d2.set(1, 25);
    std::cout << "d2 = " << d2 << " (размер 2)\n";
    std::cout << "arr == d2: " << (arr == d2) << '\n';

    std::cout << "\noperator+= / operator-= (массивы)\n";
    DynamicArray<int> e(3);
    e.set(0, 1);
    e.set(1, 2);
    e.set(2, 3);
    std::cout << "arr = " << arr << ", e = " << e << '\n';
    arr += e;
    std::cout << "+= e: " << arr << '\n';
    arr -= e;
    std::cout << "-= e: " << arr << '\n';

    DynamicArray<int> f(1);
    f.set(0, 5);
    std::cout << "f = " << f << " (размер 1)\n";
    arr += f;
    std::cout << "+= f (разные размеры): " << arr << '\n';
    arr -= f;
    std::cout << "-= f: " << arr << '\n';

    std::cout << "\noperator+= / operator-= (скаляр)\n";
    arr += 5;
    std::cout << "+= 5: " << arr << '\n';
    arr -= 3;
    std::cout << "arr -= 3: " << arr << '\n';

    std::cout << "\nbegin() / end()\n";
    std::cout << "const-обход: ";
    for (const auto& x : arr) {
        std::cout << x << ' ';
    }
    std::cout << '\n';

    for (auto& x : arr) {
        x += 1;
    }
    std::cout << "(x += 1): " << arr << '\n';

    std::cout << "\nОператоры с double\n";
    DynamicArray<double> dd(2);
    dd.set(0, 1.5);
    dd.set(1, 2.5);
    std::cout << "dd = " << dd << '\n';
    dd += 0.5;
    std::cout << "dd += 0.5: " << dd << '\n';
    dd -= 1.0;
    std::cout << "dd -= 1.0: " << dd << '\n';
    dd[0] = 3.5;
    std::cout << "dd[0] = 3.5: " << dd << '\n';
    std::cout << "dd == dd: " << (dd == dd) << '\n';

    std::cout << "\nОператоры с string\n";
    DynamicArray<std::string> ss(2);
    ss.set(0, "Привет");
    ss.set(1, "Мир");
    std::cout << "ss = " << ss << '\n';
    ss[0] = "Пока";
    std::cout << "После ss[0] = Пока: " << ss << '\n';
    DynamicArray<std::string> ss2(2);
    ss2.set(0, "Пока");
    ss2.set(1, "Мир");
    std::cout << "ss == ss2: " << (ss == ss2) << '\n';
    ss += std::string("x");
    std::cout << "ss += \"x\" (для string ничего не меняется): " << ss << '\n';
    std::cout << "Обход строк: ";
    for (const auto& x : ss) {
        std::cout << x << ' ';
    }
    std::cout << '\n';

    return 0;
}