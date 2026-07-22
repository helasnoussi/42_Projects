#include "Intern.hpp"
#include <cstdlib>
#include <ctime>

int main() {
    srand(time(0));
    std::cout << "=== Example from subject ===" << std::endl;
    Intern someRandomIntern;
    AForm* rrf;
    rrf = someRandomIntern.makeForm("robotomy request", "Bender");
    (void)rrf;
    std::cout << std::endl;

    std::cout << "=== Testing all forms ===" << std::endl;
    try {
        AForm* Max = someRandomIntern.makeForm("shrubbery creation", "garden");
        (void)Max;
        std::cout << std::endl;
    } 
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    try {
        AForm* Lando = someRandomIntern.makeForm("robotomy request", "Aline");
        (void)Lando;
        std::cout << std::endl;
    } 
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    try {
        AForm* Fifa = someRandomIntern.makeForm("presidential pardon", "Robin");
        (void)Fifa;
        std::cout << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    std::cout << "=== Testing invalid form ===" << std::endl;
    try {
        AForm* invalid = someRandomIntern.makeForm("invalid form", "nobody");
        (void)invalid;
    } 
    catch (const Intern::UnknownFormException& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}

