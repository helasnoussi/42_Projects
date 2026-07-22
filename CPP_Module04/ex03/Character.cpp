
#include "MateriaSource.hpp"
#include "Character.hpp"
#include "Cure.hpp"
#include "Ice.hpp"   


Character::Character(const std::string &name) : name(name) {
    for (int i = 0; i < 4; i++) {
        inventory[i] = NULL;
    }
    std::cout << "Character constructor called for " << name << std::endl;
}

Character::Character(const Character &other) : name(other.name) {
    std::cout << "Character copy constructor called for " << name << std::endl;
    for (int i = 0; i < 4; i++) {
        if (other.inventory[i]) {
            inventory[i] = other.inventory[i]->clone();
        } else {
            inventory[i] = NULL;
        }
    }
}

Character &Character::operator=(const Character &other) {
    std::cout << "Character copy assignment operator called for " << name << std::endl;
    if (this != &other) {
        name = other.name;
        for (int i = 0; i < 4; i++) {
            delete inventory[i];
            if (other.inventory[i]) {
                inventory[i] = other.inventory[i]->clone();
            } else {
                inventory[i] = NULL;
            }
        }
    }
    return *this;
}

Character::~Character() {
    for (int i = 0; i < 4; i++) {
        delete inventory[i];
    }
    std::cout << "Character destructor called for " << name << std::endl;
}

const std::string &Character::getName() const {
    return name;
}

void Character::equip(AMateria *m) {
    if (m == NULL) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (inventory[i] == NULL) {
            inventory[i] = m;
            std::cout << name << " equipped " << m->getType() << " in slot " << i << std::endl;
            return;
        }
    }
    std::cout << name << "'s inventory is full, cannot equip " << m->getType() << std::endl;
}

void Character::unequip(int idx) {
    if (idx >= 0 && idx < 4) {
        if (inventory[idx]) {
            std::cout << name << " unequipped " << inventory[idx]->getType() << " from slot " << idx << std::endl;
            inventory[idx] = NULL;
        }
    }
}

void Character::use(int idx, ICharacter &target) {
    if (idx >= 0 && idx < 4 && inventory[idx]) {
        inventory[idx]->use(target);
    }
}
