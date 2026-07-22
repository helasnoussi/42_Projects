#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <sstream>
#include <cstdlib>
#include <ctime>

int main() {
    srand(time(0));
    std::cout << "=== TEST 1: Successful executions ===" << std::endl;
    try {
        Bureaucrat top_level("President", 1);
        ShrubberyCreationForm shrub("garden");
        RobotomyRequestForm robotomy("Aline");
        PresidentialPardonForm pardon("Robin");
        
        std::cout << top_level << std::endl;
        
        shrub.beSigned(top_level);
        top_level.executeForm(shrub);
        
        robotomy.beSigned(top_level);
        top_level.executeForm(robotomy);
        
        pardon.beSigned(top_level);
        top_level.executeForm(pardon);
    }
    catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }

    std::cout << "\n=== TEST 2: Execution without signing ===" << std::endl;
    try {
        Bureaucrat bureaucrat("Johnny", 50);
        ShrubberyCreationForm shrub("park");
        
        std::cout << bureaucrat << std::endl;
        std::cout << shrub << std::endl;
        
        bureaucrat.executeForm(shrub);  // Should fail - not signed
    }
    catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }

    std::cout << "\n=== TEST 3: Grade too low for signing ===" << std::endl;
    try {
        Bureaucrat lowRank("Amelie", 150);
        PresidentialPardonForm pardon("Charlie");
        
        std::cout << lowRank << std::endl;
        
        lowRank.promote();
        lowRank.promote();
        std::cout << "After promotion: " << lowRank << std::endl;
        
        pardon.beSigned(lowRank);  // Will fail - grade 148 > 25 (needed to sign)
    }
    catch (const std::exception& e) {
        std::cout << "Couldn't sign the form: " << e.what() << std::endl;
    }

    std::cout << "\n=== TEST 4: Signing OK, but execution fails ===" << std::endl;
    try {
        Bureaucrat Dereck("Dereck", 70);
        RobotomyRequestForm robotomy("Diane");
        
        std::cout << Dereck << std::endl;
        
        robotomy.beSigned(Dereck);  // OK - grade 70 <= 72 for signing
        std::cout << "Form signed successfully" << std::endl;
        Dereck.executeForm(robotomy);  // Will fail - grade 70 > 45 (needed to execute)
    }
    catch (const std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    std::cout << "\n=== TEST 5: Robotomy 10 times (random outcomes) ===" << std::endl;
    try {
        Bureaucrat Emy("Emy", 45);
        std::cout << Emy << std::endl;
        
        for (int i = 1; i <= 10; ++i) {
            std::stringstream ss;
            ss << "Patient_" << i;
            RobotomyRequestForm robotomy(ss.str());
            robotomy.beSigned(Emy);
            std::cout << "Attempt " << i << ": ";
            Emy.executeForm(robotomy);
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }

    return 0;
}
