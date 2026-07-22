#include "Cat.hpp"

Cat::Cat() {
    _type = "Cat";
    std::cout << "Cat default constructor called" << std::endl;
    _brain = new Brain();
}

Cat::~Cat() {
    delete _brain;
    std::cout << "Cat destructor called" << std::endl;
}

Cat::Cat(const Cat &other) : Animal(other) {
    std::cout << "Cat copy constructor called" << std::endl;
    _brain = new Brain();
    *this = other;
}

Cat &Cat::operator=(const Cat &other) {
    std::cout << "Cat copy assignment operator called" << std::endl;
    if (this != &other) {
        _type = other._type;
        *_brain = *other._brain;
    }
    return *this;
}

void Cat::makeSound() const {
    std::cout << "Meow meow" << std::endl;
}

void Cat::setIdea(int index, const std::string &idea) {
    _brain->setIdea(index, idea);
}

std::string Cat::getIdea(int index) const {
    return _brain->getIdea(index);
}