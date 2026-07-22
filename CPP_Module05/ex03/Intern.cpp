
#include "Intern.hpp"

typedef AForm* (*FormCreator)(const std::string&);

static AForm* _createShrubbery(const std::string& target) {
    return new ShrubberyCreationForm(target);
}

static AForm* _createRobotomy(const std::string& target) {
    return new RobotomyRequestForm(target);
}

static AForm* _createPardon(const std::string& target) {
    return new PresidentialPardonForm(target);
}
#include <iostream>

Intern::Intern() {}
Intern::Intern(const Intern& other) { (void)other; }
Intern& Intern::operator=(const Intern& other) { (void)other; return *this; }
Intern::~Intern() {}

AForm* Intern::makeForm(const std::string& formName, const std::string& target) const {
    struct FormEntry {
        const char* name;
        FormCreator creator;
    };
    
    static const FormEntry forms[] = {
        {"shrubbery creation", _createShrubbery},
        {"robotomy request", _createRobotomy},
        {"presidential pardon", _createPardon}
    };
    
    for (size_t i = 0; i < 3; ++i) {
        if (formName == forms[i].name) {
            std::cout << "Intern creates " << formName << " form." << std::endl;
            return forms[i].creator(target);
        }
    }
    throw UnknownFormException();
}

const char* Intern::UnknownFormException::what() const throw() {
    return "Unknown form type requested!";
}


