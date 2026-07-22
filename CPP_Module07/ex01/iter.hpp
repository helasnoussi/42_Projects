
#pragma once
#include <cstddef>
#include <iostream>

template <typename T>
void iter(T* array, const size_t length, void (*func)(T&)) {
    for (size_t i = 0; i < length; ++i) {
        func(array[i]);
    }
}   

template <typename T>
void iter(const T* array, const size_t length, void (*func)(const T&)) {
    for (size_t i = 0; i < length; ++i) {
        func(array[i]);
    }
}

template <typename T>
void printFloat(const T& elem) {
    std::cout << elem << "f ";
}