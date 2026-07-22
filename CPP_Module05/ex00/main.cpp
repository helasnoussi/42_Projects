#include "Bureaucrat.hpp"
int main() {
    try {
        Bureaucrat Aline("Aline", 2);
        std::cout << Aline << std::endl;

        Aline.promote(); // This should succeed
        std::cout << "After promotion: " << Aline << std::endl;

        Aline.promote(); // This should throw an exception (grade too high)
    } catch (const std::exception& e) {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }

    try {
        Bureaucrat Celine("Celine", 149);
        std::cout << Celine << std::endl;

        Celine.demote(); // This should succeed
        std::cout << "After demotion: " << Celine << std::endl;

        Celine.demote(); // This should throw an exception (grade too low)
    } catch (const std::exception& e) {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }

    return 0;
}