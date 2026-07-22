
#include "PresidentialPardonForm.hpp"
#include <iostream>

PresidentialPardonForm::PresidentialPardonForm()
    : AForm("Default", 25, 5), _target("Default")
{}

PresidentialPardonForm::PresidentialPardonForm(const std::string& target) 
    : AForm(target, 25, 5), _target(target)
{
}

PresidentialPardonForm::PresidentialPardonForm(const PresidentialPardonForm& other)
    : AForm(other), _target(other._target)
{}

PresidentialPardonForm::~PresidentialPardonForm() {}

PresidentialPardonForm& PresidentialPardonForm::operator=(const PresidentialPardonForm& other) {
    if (this != &other) {
        AForm::operator=(other);
        _target = other._target;
    }
    return *this;
}

void PresidentialPardonForm::doExecute(const Bureaucrat&) const {
    std::cout << _target << " has been pardoned by Zaphod Beeblebrox." << std::endl;
}


