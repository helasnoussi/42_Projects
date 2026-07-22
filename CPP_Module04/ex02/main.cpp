
#include "AAnimal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"

int main() {
    const AAnimal* j = new Dog();
    const AAnimal* i = new Cat();

    std::cout << j->getType() << " " << std::endl;
    std::cout << i->getType() << " " << std::endl;

    i->makeSound(); // will output the cat sound!
    j->makeSound();

    std::cout << "\n=== Deep copy test (Cat) ===" << std::endl;
    Cat original;
    original.setIdea(0, "Sleep all the day");

    Cat copy(original);
    copy.setIdea(0, "Destroy toys");

    std::cout << "Original idea[0]: " << original.getIdea(0) << std::endl;
    std::cout << "Copy idea[0]    : " << copy.getIdea(0) << std::endl;

    delete j;
    delete i;

    return 0;
}