
#include "easyfind.hpp"
#include <iostream>
#include <vector>
#include <list>
#include <stdexcept>


int main()
{
    int vecValues[] = {1, 2, 3, 4, 5};
    int lstValues[] = {10, 20, 30, 40, 50};
    std::vector<int> vec(vecValues, vecValues + 5);
    std::list<int> lst(lstValues, lstValues + 5);

    try {
        std::vector<int>::iterator vecIt = easyfind(vec, 3);
        std::cout << "Finding 3 in vector: " << *vecIt << std::endl;

        std::list<int>::iterator lstIt = easyfind(lst, 20);
        std::cout << "Finding 20 in list: " << *lstIt << std::endl;

        vecIt = easyfind(vec, 6);
        std::cout << "Finding 6 in vector: " << *vecIt << std::endl;
    } catch (const std::runtime_error& e) {
        std::cout << e.what() << std::endl;
    }

    return 0;
}
