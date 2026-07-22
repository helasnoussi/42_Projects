
#include "RPN.hpp"
#include <sstream>

RPN::RPN() {}
RPN::~RPN() {}
RPN::RPN(const RPN& other) : operands(other.operands) {}
RPN& RPN::operator=(const RPN& other) {
    if (this != &other) {
        operands = other.operands;
    }
    return *this;
}

void RPN::evaluate(const std::string& expression) {
    std::istringstream iss(expression);
    std::string token;
    while (iss >> token) {
        if (isNumber(token)) {
            std::istringstream numberStream(token);
            int value = 0;
            numberStream >> value;
            operands.push(value);
        } else if (isOperator(token)) {
            performOperation(token);
        } else {
            throw std::invalid_argument("Invalid token: " + token);
        }
    }
    if (operands.size() != 1) {
        throw std::runtime_error("Invalid RPN expression");
    }
    std::cout << operands.top() << std::endl;
}

void RPN::performOperation(const std::string& op) {
    if (operands.size() < 2) {
        throw std::runtime_error("Not enough operands for operation: " + op);
    }
    int b = operands.top(); operands.pop();
    int a = operands.top(); operands.pop();
    if (op == "+") {
        operands.push(a + b);
    } else if (op == "-") {
        operands.push(a - b);
    } else if (op == "*") {
        operands.push(a * b);
    } else if (op == "/") {
        if (b == 0) {
            throw std::runtime_error("Division by zero");
        }
        operands.push(a / b);
    } else {
        throw std::invalid_argument("Unknown operator: " + op);
    }
}

bool RPN::isOperator(const std::string& token) {
    return token == "+" || token == "-" || token == "*" || token == "/";
}

bool RPN::isNumber(const std::string& token) {
    for (std::string::const_iterator it = token.begin(); it != token.end(); ++it) {
        if (!std::isdigit(*it)) {
            return false;
        }
    }
    return !token.empty();
}




