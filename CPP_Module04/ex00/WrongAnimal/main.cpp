#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

int main() {
    WrongAnimal *animal = new WrongAnimal();
    WrongCat *wrongCat = new WrongCat();
    WrongAnimal *catAsAnimal = wrongCat;

    animal->makeSound();
    catAsAnimal->makeSound();

    delete wrongCat;
    delete animal;
    return 0;
}
