
#pragma once
#include <cstddef>
#include <stdexcept>
#include <algorithm>

template <typename T>
class Array {
    private:
        T* _array;
        size_t _size;
    public:
        Array() : _array(NULL), _size(0) {}
        Array(size_t n) : _array(NULL), _size(n) {
            if (_size > 0)
                _array = new T[_size]();
        }
        Array(const Array& other) : _array(NULL), _size(other._size) {
            if (_size > 0) {
                _array = new T[_size]();
                for (size_t i = 0; i < _size; ++i) {
                    _array[i] = other._array[i];
                }
            }
        }
        ~Array() { delete[] _array; }
        Array& operator=(const Array& other) {
            if (this != &other) {
                Array tmp(other);
                swap(tmp);
            }
            return *this;
        }
        void swap(Array& other) {
            std::swap(_array, other._array);
            std::swap(_size, other._size);
        }
        T& operator[](size_t index) {
            if (index >= _size) {
                throw std::out_of_range("Index out of bounds");
            }
            return _array[index];
        }
        const T& operator[](size_t index) const {
            if (index >= _size) {
                throw std::out_of_range("Index out of bounds");
            }
            return _array[index];
        }
        size_t size() const { return _size; }
};