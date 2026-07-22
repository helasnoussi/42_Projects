#include "Form.hpp"

Form::Form() : _name("Default"), _isSigned(false), _gradeToSign(150), _gradeToExecute(150) {}

Form::Form(const std::string& name, int gradeToSign, int gradeToExecute) 
    : _name(name), _isSigned(false), _gradeToSign(gradeToSign), _gradeToExecute(gradeToExecute) {
    if (gradeToSign < 1 || gradeToExecute < 1) {
        throw GradeTooHighException();
    } else if (gradeToSign > 150 || gradeToExecute > 150) {
        throw GradeTooLowException();
    }
}

Form::Form(const Form& other)
    : _name(other._name), _isSigned(other._isSigned), _gradeToSign(other._gradeToSign), _gradeToExecute(other._gradeToExecute) {}

Form::~Form() {}

Form& Form::operator=(const Form& other) {
    if (this != &other) {
        _isSigned = other._isSigned;
    }
    return *this;
}

const std::string& Form::getName() const {
    return _name;
}

bool Form::isSigned() const {
    return _isSigned;
}

int Form::getGradeToSign() const {
    return _gradeToSign;
}

int Form::getGradeToExecute() const {
    return _gradeToExecute;
}

void Form::beSigned(const Bureaucrat& bureaucrat) {
    if (_isSigned) {
        throw FormAlreadySignedException();
    }
    if (bureaucrat.getGrade() > _gradeToSign) {
        throw GradeTooLowException();
    }
    _isSigned = true;
}

const char* Form::GradeTooHighException::what() const throw() {
    return "Grade is too high! Minimum grade is 1.";
}

const char* Form::GradeTooLowException::what() const throw() {
    return "Grade is too low! Maximum grade is 150.";
}

const char* Form::FormAlreadySignedException::what() const throw() {
    return "Form is already signed!";
}


std::ostream& operator<<(std::ostream& os, const Form& form) {
    os << form.getName() << ", form signed " << (form.isSigned() ? "yes" : "no")
       << ", sign grade " << form.getGradeToSign()
       << ", execute grade " << form.getGradeToExecute() << ".";
    return os;
}




