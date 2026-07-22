#include "ShrubberyCreationForm.hpp"
#include <iostream>

ShrubberyCreationForm::ShrubberyCreationForm()
    : AForm("Default", 145, 137), _target("Default")
{}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string& target) 
    : AForm(target, 145, 137), _target(target)
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm& other)
    : AForm(other), _target(other._target)
{}

ShrubberyCreationForm::~ShrubberyCreationForm() {}

ShrubberyCreationForm& ShrubberyCreationForm::operator=(const ShrubberyCreationForm& other) {
    if (this != &other) {
        AForm::operator=(other);
        _target = other._target;
    }
    return *this;
}

void ShrubberyCreationForm::doExecute(const Bureaucrat& executor) const {
    std::string filename = _target + "_shrubbery";
    std::ofstream file(filename.c_str());
    
    if (!file.is_open()) {
        throw std::runtime_error("Could not create file: " + filename);
    }

    file << "    ^           ^" << std::endl;
    file << "   ^^^         ^^^" << std::endl;
    file << "  ^^^^^       ^^^^^" << std::endl;
    file << "   ^^^         ^^^" << std::endl;
    file << "    ^           ^" << std::endl;
    
    file.close();
    std::cout << executor.getName() << " executed " << getName() << " - created " << filename << std::endl;
}
