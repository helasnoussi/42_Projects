
#include "Base.hpp"

Base::~Base() {}

Base* generate(void)
{
    static bool seeded = false; //  Ensure srand is called only once
    if (!seeded)
    {
        srand(static_cast<unsigned int>(time(0))); 
        seeded = true;
    }
    int randomValue = rand() % 3; 

    switch (randomValue)
    {
        case 0:
            return new A();
        case 1:
            return new B();
        case 2:
            return new C();
        default:
            return NULL;
    }
}

void identify(Base* p) // Identify the type of the object pointed to by p
{
    if (dynamic_cast<A*>(p))
        std::cout << "A" << std::endl;
    else if (dynamic_cast<B*>(p))
        std::cout << "B" << std::endl;
    else if (dynamic_cast<C*>(p))
        std::cout << "C" << std::endl;
    else
        std::cout << "Unknown type" << std::endl;
}

void identify(Base& p) // Identify the type of the object referenced by p
{
    try
    {
        (void)dynamic_cast<A&>(p);
        std::cout << "A" << std::endl;
        return;
    }
    catch (const std::exception&) {}

    try
    {
        (void)dynamic_cast<B&>(p);
        std::cout << "B" << std::endl;
        return;
    }
    catch (const std::exception&) {}

    try
    {
        (void)dynamic_cast<C&>(p);
        std::cout << "C" << std::endl;
        return;
    }
    catch (const std::exception&) {}

    std::cout << "Unknown type" << std::endl;
}




