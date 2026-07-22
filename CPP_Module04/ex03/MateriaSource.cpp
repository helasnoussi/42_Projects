
#include "MateriaSource.hpp"    

MateriaSource::MateriaSource() {
    for (int i = 0; i < 4; i++) {
        materias[i] = NULL;
    }
    std::cout << "MateriaSource default constructor called" << std::endl;
}

MateriaSource::MateriaSource(const MateriaSource &other) {
    std::cout << "MateriaSource copy constructor called" << std::endl;
    for (int i = 0; i < 4; i++) {
        if (other.materias[i]) {
            materias[i] = other.materias[i]->clone();
        } else {
            materias[i] = NULL;
        }
    }
}

MateriaSource &MateriaSource::operator=(const MateriaSource &other) {
    std::cout << "MateriaSource copy assignment operator called" << std::endl;
    if (this != &other) {
        for (int i = 0; i < 4; i++) {
            delete materias[i];
            if (other.materias[i]) {
                materias[i] = other.materias[i]->clone();
            } else {
                materias[i] = NULL;
            }
        }
    }
    return *this;
}

MateriaSource::~MateriaSource() {
    for (int i = 0; i < 4; i++) {
        delete materias[i];
    }
    std::cout << "MateriaSource destructor called" << std::endl;
}

void MateriaSource::learnMateria(AMateria *m) {
    if (m == NULL) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (materias[i] == NULL) {
            materias[i] = m->clone();
            std::cout << "MateriaSource learned " << m->getType() << std::endl;
            return;
        }
    }
    std::cout << "MateriaSource cannot learn more than 4 materias" << std::endl;
}

AMateria *MateriaSource::createMateria(const std::string &type) {
    for (int i = 0; i < 4; i++) {
        if (materias[i] && materias[i]->getType() == type) {
            return materias[i]->clone();
        }
    }
    std::cout << "MateriaSource does not have materia of type " << type << std::endl;
    return NULL;
}


