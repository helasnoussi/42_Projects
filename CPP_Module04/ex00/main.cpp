#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal/WrongAnimal.hpp"
#include "WrongAnimal/WrongCat.hpp"

int main() {
    std::cout << "=== CONSTRUCTORS ===" << std::endl;
    const Animal* meta = new Animal();
    const Animal* j = new Dog();
    const Animal* i = new Cat();
    const WrongCat* wrongCat = new WrongCat();
    const WrongAnimal* wrong = wrongCat;

    std::cout << "\n=== TYPES ===" << std::endl;
    std::cout << "Dog type   : " << j->getType() << std::endl;
    std::cout << "Cat type   : " << i->getType() << std::endl;
    std::cout << "Wrong type : " << wrong->getType() << std::endl;

    std::cout << "\n=== SOUNDS (virtual) ===" << std::endl;
    std::cout << "Cat -> ";
    i->makeSound(); // will output the cat sound!
    std::cout << "Dog -> ";
    j->makeSound();
    std::cout << "Animal -> ";
    meta->makeSound();

    std::cout << "\n=== SOUNDS (wrong / non-virtual) ===" << std::endl;
    std::cout << "WrongAnimal* -> WrongCat : ";
    wrong->makeSound();

    std::cout << "\n=== DELETE ===" << std::endl;

    delete wrongCat;
    delete i;
    delete j;
    delete meta;

    return 0;
}
