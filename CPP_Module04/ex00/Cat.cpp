#include "Cat.hpp"

Cat::Cat() {
    _type = "Cat";
    std::cout << "Cat default constructor called" << std::endl;
}

Cat::~Cat() {
    std::cout << "Cat destructor called" << std::endl;
}

Cat::Cat(const Cat &other) : Animal(other) {
    std::cout << "Cat copy constructor called" << std::endl;
    *this = other;
}

Cat &Cat::operator=(const Cat &other) {
    std::cout << "Cat copy assignment operator called" << std::endl;
    if (this != &other)
        _type = other._type;
    return *this;
}

void Cat::makeSound() const {
    std::cout << "Meow meow" << std::endl;
}