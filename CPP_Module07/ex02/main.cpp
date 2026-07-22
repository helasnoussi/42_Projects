#include <iostream>
#include <string>
#include "Array.hpp"

#define MAX_VAL 750

int main(void)
{
    Array<int> ints(5);
    for (size_t i = 0; i < ints.size(); ++i)
        ints[i] = static_cast<int>(i * 10);
    std::cout << "ints: ";
    for (size_t i = 0; i < ints.size(); ++i)
        std::cout << ints[i] << ' ';
    std::cout << "(size = " << ints.size() << ')' << std::endl;

    Array<int> intsCopy(ints);
    intsCopy[0] = 999;
    std::cout << "intsCopy: ";
    for (size_t i = 0; i < intsCopy.size(); ++i)
        std::cout << intsCopy[i] << ' ';
    std::cout << std::endl;

    std::cout << "ints: "; // Vérifie que ints n'est pas modifié
    for (size_t i = 0; i < ints.size(); ++i)
        std::cout << ints[i] << ' ';
    std::cout << std::endl;

    Array<int> intsAssigned; //
    intsAssigned = ints;
    intsAssigned[2] = -42;
    std::cout << "intsAssigned: ";
    for (size_t i = 0; i < intsAssigned.size(); ++i)
        std::cout << intsAssigned[i] << ' ';
    std::cout << std::endl;

    Array<float> floats(4);
    for (size_t i = 0; i < floats.size(); ++i)
        floats[i] = static_cast<float>(i) + 0.5f;
    std::cout << "floats: ";
    for (size_t i = 0; i < floats.size(); ++i)
        std::cout << floats[i] << "f ";
    std::cout << std::endl;

    Array<std::string> words(3);
    words[0] = "Hello";
    words[1] = "Array";
    words[2] = "Template";
    std::cout << "words: ";
    for (size_t i = 0; i < words.size(); ++i)
        std::cout << words[i] << ' ';
    std::cout << std::endl;

    try
    {
        ints[-1] = 0;
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }

    try 
    {
        Array<int> numbers(MAX_VAL); //on crer un tableau de 750 int si on veut acceder a l'indice 750 on depasse le tableau et on doit attraper l'exception
        numbers[MAX_VAL] = 0;
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }

    return 0;
}