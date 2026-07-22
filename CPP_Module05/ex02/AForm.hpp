#pragma once
#include "Bureaucrat.hpp"
#include <iostream>

class AForm {
    private:
        const std::string _name;
        bool _isSigned;
        const int _gradeToSign;
        const int _gradeToExecute;

    public:
        AForm();
        AForm(const std::string& name, int gradeToSign, int gradeToExecute);
        AForm(const AForm& other);
        virtual ~AForm();

        AForm& operator=(const AForm& other);

        const std::string& getName() const;
        bool isSigned() const;
        int getGradeToSign() const;
        int getGradeToExecute() const;

        void beSigned(const Bureaucrat& bureaucrat); // Method to sign the form
        void execute(const Bureaucrat& executor) const; // Execute the form with validation

    protected:
        virtual void doExecute(const Bureaucrat& executor) const = 0; // Pure virtual function for concrete action

    class GradeTooHighException : public std::exception {
        public:
            const char* what() const throw();
    };

    class GradeTooLowException : public std::exception {
        public:
            const char* what() const throw();
    };

    class SignGradeTooLowException : public std::exception {
        public:
            const char* what() const throw();
    };

    class ExecGradeTooLowException : public std::exception {
        public:
            const char* what() const throw();
    };

    class NotSignedException : public std::exception {
        public:
            const char* what() const throw();
    };

    class FormAlreadySignedException : public std::exception {
        public:
            const char* what() const throw();
    };
};

std::ostream& operator<<(std::ostream& os, const AForm& form);
