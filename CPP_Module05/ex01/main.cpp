#include "Bureaucrat.hpp"
#include "Form.hpp"

int main() {
    try {
        Bureaucrat Aline("Aline", 2);
        Form topSecret("TopSecret", 2, 50);
        std::cout << Aline << std::endl;
        std::cout << topSecret << std::endl;

        Aline.signForm(topSecret); // should succeed
        std::cout << "After signing: " << topSecret << std::endl;

        Aline.signForm(topSecret); // try to sign again, shoudl fail
        std::cout << "After signing: " << topSecret << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }

    try {
        Bureaucrat Robin("Robin", 149);
        Form contract("Contract", 50, 100);
        std::cout << Robin << std::endl;
        std::cout << contract << std::endl;

        Robin.signForm(contract); // should fail (grade too low)
    } 
    catch (const std::exception& e) {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }

    return 0;
}
