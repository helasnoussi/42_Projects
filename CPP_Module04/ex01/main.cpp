#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"

static void testDeepCopyCat()
{
    std::cout << "\n=== DEEP COPY CAT ===" << std::endl;
    Cat original;
    original.setIdea(0, "Chase mice");

    Cat copy = original;
    original.setIdea(0, "Sleep all day");

    std::cout << "Original idea: " << original.getIdea(0) << std::endl;
    std::cout << "Copy idea    : " << copy.getIdea(0) << std::endl;
}

static void testDeepCopyDog()
{
    std::cout << "\n=== DEEP COPY DOG ===" << std::endl;
    Dog original;
    original.setIdea(0, "Guard the house");

    Dog copy = original;
    original.setIdea(0, "Play in the park");

    std::cout << "Original idea: " << original.getIdea(0) << std::endl;
    std::cout << "Copy idea    : " << copy.getIdea(0) << std::endl;
}

int main()
{
    const int size = 6;
    Animal *animals[size];

    std::cout << "\n=== ZOO FILL ===" << std::endl;
    for (int i = 0; i < size / 2; i++) {
        animals[i] = new Dog();
    }
    for (int i = size / 2; i < size; i++) {
        animals[i] = new Cat();
    }

    std::cout << "\n=== ZOO SOUNDS ===" << std::endl;
    for (int i = 0; i < size; i++) {
        std::cout << "animals[" << i << "] (" << animals[i]->getType() << ") -> ";
        animals[i]->makeSound();
    }

    std::cout << "\n=== ZOO DELETE ===" << std::endl;
    for (int i = 0; i < size; i++) {
        delete animals[i];
    }

    testDeepCopyCat();
    testDeepCopyDog();

    return 0;
}