#include "replace_file.hpp"

#include <iostream>

int main(int argc, char** argv)
{
    if (argc != 4)
    {
        std::cerr << "Usage: ./replace_file <filename> <s1> <s2>" << std::endl;
        return 1;
    }

    if (!replace_file(argv[1], argv[2], argv[3]))
        return 1;

    return 0;
}