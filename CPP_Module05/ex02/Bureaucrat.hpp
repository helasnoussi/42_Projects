#ifndef BUREAUCRAT_HPP
#define BUREAUCRAT_HPP

#include <iostream>
#include <exception>
#include <string>

class AForm;  // Forward declaration

class Bureaucrat {
    private:
        const std::string _name;
        int _grade;

    public:
        Bureaucrat();
        Bureaucrat(const std::string& name, int grade);
        Bureaucrat(const Bureaucrat& other);
        ~Bureaucrat();

        Bureaucrat& operator=(const Bureaucrat& other);

        const std::string& getName() const;
        int getGrade() const;

        void promote(); // Increases the grade (decreases the numerical value) 
        void demote(); // Decreases the grade (increases the numerical value)
        void signForm(AForm& form) const; // Attempt to sign a form
        void executeForm(const AForm& form) const;  // Execute a form

    class GradeTooHighException : public std::exception {
        public:
        const char* what() const throw();
    };

    class GradeTooLowException : public std::exception {
    public:
        const char* what() const throw();
    };
};

std::ostream& operator<<(std::ostream& os, const Bureaucrat& bureaucrat); // Overload the insertion operator to print the Bureaucrat's information

#endif 