
#pragma once
#include <stack>
#include <string>
#include <stdexcept>
#include <cctype>   
#include <iostream>
#include <vector>

template<typename T>
class MyContainer {
    public:
        MyContainer() {}
        void push_back(const T& value) { data.push_back(value); }
        size_t size() const { return data.size(); }
        const T& operator[](size_t idx) const { return data[idx]; }
        T& operator[](size_t idx) { return data[idx]; }
    private:
        std::vector<T> data;
};  

class RPN {
    public:
        RPN();
        ~RPN();
        RPN(const RPN& other);
        RPN& operator=(const RPN& other);
        void evaluate(const std::string& expression);
    private:
        std::stack<int> operands;
        void performOperation(const std::string& op);
        bool isOperator(const std::string& token);
        bool isNumber(const std::string& token);
};