#include "Base.hpp"

int main()
{
    Base* base = generate();
    std::cout << "Identifying using pointer: ";
    identify(base);
    std::cout << "Identifying using reference: ";
    identify(*base);
    delete base;
    return 0;
}
