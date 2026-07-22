
#pragma once

#include <algorithm>
#include <iterator>
#include <stdexcept>
#include <limits>
#include <vector>
#include <exception>

class Span {
private:
    unsigned int n;
    std::vector<int> numbers;

public:
    Span(unsigned int n);// Add a single number to the Span
    void addNumber(int number); // Add a range of numbers to the Span using iterators.
    template <typename InputIt> 
    void addRange(InputIt first, InputIt last) {
        typedef typename std::iterator_traits<InputIt>::difference_type diff_t;
        diff_t dist = std::distance(first, last);
        if (dist < 0) dist = 0; 
        std::size_t count = static_cast<std::size_t>(dist);
        if (numbers.size() + count > n) {
            throw SpanFullException();
        }
        for (; first != last; ++first) { // Convert each value to `int` using `static_cast<int>` when inserting.
            numbers.push_back(static_cast<int>(*first));
        }
    }
    int shortestSpan() const;
    int longestSpan() const;

    class SpanFullException : public std::exception {
    public:
        const char* what() const throw() {
            return "Span is full";
        }
    };

    class NotEnoughNumbersException : public std::exception {
    public:
        const char* what() const throw() {
            return "Not enough numbers in Span";
        }
    };
};
