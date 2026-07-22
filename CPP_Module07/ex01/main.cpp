#include <iostream>
#include <string>
#include "iter.hpp"

template <typename T>
void print(const T& elem) {
    std::cout << elem << ' ';
}

template <typename T>
void increment(T& elem) {
    elem += 1;
}

int main(void) {
    int intArray[] = {1, 2, 3, 4, 5};
    std::cout << "Integer array (print): ";
    iter(intArray, 5, print<int>);
    std::cout << std::endl;

    std::cout << "Incrementing integer array... " << std::endl;
    iter(intArray, 5, increment<int>);
    std::cout << "After increment: ";
    iter(intArray, 5, print<int>);
    std::cout << std::endl;

    float floatArray[] = {1.5f, 2.5f, 3.5f};
    std::cout << "Float array: ";
    iter(floatArray, 3, printFloat);
    std::cout << std::endl;

    std::string strArray[] = {"Hello", "World", "C++"};
    std::cout << "String array: ";
    iter(strArray, 3, print<std::string>);
    std::cout << std::endl;

    const int constIntArray[] = {10, 20, 30};
    std::cout << "Const int array: ";
    iter(constIntArray, 3, print<int>);
    std::cout << std::endl;

    double doubleArray[] = {1.1, 2.2, 3.3, 4.4};
    const size_t doubleLength = 4;
    std::cout << "Double array: ";
    iter(doubleArray, doubleLength, print<double>);
    std::cout << std::endl;

    return 0;
}