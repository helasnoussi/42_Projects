#include "Zombie.hpp"

Zombie::Zombie() : name(" ") {
}

Zombie::Zombie(std::string name) : name(name) {
    std::cout << "Zombie " << name << " created." << std::endl;
}

Zombie::~Zombie() {
    std::cout << "Zombie " << name << " destroyed." << std::endl;
}

void Zombie::setName(const std::string& zombieName) {
    name = zombieName;
}

void Zombie::announce() const {
    std::cout << name << ": Moar Brainz!" << std::endl;
}

