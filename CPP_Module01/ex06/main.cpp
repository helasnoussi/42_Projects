#include "HarlFilter.hpp"

int main(int argc, char **argv)
{
    Harl harl;

    if (argc == 1)
        harl.complain("");
    else
        harl.complain(argv[1]);
    return (0);
}
