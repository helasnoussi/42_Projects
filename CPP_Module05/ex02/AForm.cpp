#include "AForm.hpp"

AForm::AForm() : _name("Default"), _isSigned(false), _gradeToSign(150), _gradeToExecute(150) {}

AForm::AForm(const std::string& name, int gradeToSign, int gradeToExecute) 
    : _name(name), _isSigned(false), _gradeToSign(gradeToSign), _gradeToExecute(gradeToExecute) {
    if (gradeToSign < 1 || gradeToExecute < 1) {
        throw GradeTooHighException();
    } else if (gradeToSign > 150 || gradeToExecute > 150) {
        throw GradeTooLowException();
    }
}

AForm::AForm(const AForm& other)
    : _name(other._name), _isSigned(other._isSigned), _gradeToSign(other._gradeToSign), _gradeToExecute(other._gradeToExecute) {}

AForm::~AForm() {}

AForm& AForm::operator=(const AForm& other) {
    if (this != &other) {
        _isSigned = other._isSigned;
    }
    return *this;
}

const std::string& AForm::getName() const {
    return _name;
}

bool AForm::isSigned() const {
    return _isSigned;
}

int AForm::getGradeToSign() const {
    return _gradeToSign;
}

int AForm::getGradeToExecute() const {
    return _gradeToExecute;
}

void AForm::beSigned(const Bureaucrat& bureaucrat) {
    if (_isSigned) {
        throw FormAlreadySignedException();
    }
    if (bureaucrat.getGrade() > _gradeToSign) {
        throw SignGradeTooLowException();
    }
    _isSigned = true;
}

void AForm::execute(const Bureaucrat& executor) const {
    if (!_isSigned) {
        throw NotSignedException();
    }
    if (executor.getGrade() > _gradeToExecute) {
        throw ExecGradeTooLowException();
    }
    doExecute(executor);
}

const char* AForm::GradeTooHighException::what() const throw() {
    return "Grade is too high! Minimum grade is 1.";
}

const char* AForm::GradeTooLowException::what() const throw() {
    return "Grade is too low! Maximum grade is 150.";
}

const char* AForm::SignGradeTooLowException::what() const throw() {
    return "Grade is too low to sign this form.";
}

const char* AForm::ExecGradeTooLowException::what() const throw() {
    return "Grade is too low to execute this form.";
}

const char* AForm::NotSignedException::what() const throw() {
    return "Form is not signed.";
}

const char* AForm::FormAlreadySignedException::what() const throw() {
    return "Form is already signed!";
}


std::ostream& operator<<(std::ostream& os, const AForm& form) {
    os << form.getName() << ", form signed " << (form.isSigned() ? "yes" : "no")
       << ", sign grade " << form.getGradeToSign()
       << ", execute grade " << form.getGradeToExecute() << ".";
    return os;
}


