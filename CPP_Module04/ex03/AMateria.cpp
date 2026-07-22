
#include "AMateria.hpp"

AMateria::AMateria(std::string const &type) : type(type) {
    std::cout << "AMateria constructor called for type: " << type << std::endl;
}

AMateria::~AMateria() {
    std::cout << "AMateria destructor called for type: " << type << std::endl;
}

std::string const &AMateria::getType() const {
    return type;
}

