#include "Dog.hpp"

Dog::Dog() {
    _type = "Dog";
    std::cout << "Dog default constructor called" << std::endl;
    _brain = new Brain();
}

Dog::~Dog() {
    delete _brain;
    std::cout << "Dog destructor called" << std::endl;
}

Dog::Dog(const Dog &other) : Animal(other) {
    std::cout << "Dog copy constructor called" << std::endl;
    _brain = new Brain();
    *this = other;
}

Dog &Dog::operator=(const Dog &other) {
    std::cout << "Dog copy assignment operator called" << std::endl;
    if (this != &other) {
        _type = other._type;
        *_brain = *other._brain;
    }
    return *this;
}

void Dog::makeSound() const {
    std::cout << "Woof woof" << std::endl;
}

void Dog::setIdea(int index, const std::string &idea) {
    _brain->setIdea(index, idea);
}

std::string Dog::getIdea(int index) const {
    return _brain->getIdea(index);
}