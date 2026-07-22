#include "PhoneBook.hpp"
#include <iostream>
#include <iomanip>
#include <cstdlib>

PhoneBook::PhoneBook(void) : _index(0), _totalContacts(0)
{
}

PhoneBook::~PhoneBook(void)
{
}

static std::string	getInput(std::string message)
{
	std::string	input;

	std::cout << message;
	std::getline(std::cin, input);
	if (std::cin.eof())
	{
		std::cout << std::endl;
		exit(0);
	}
	return (input);
}

void	PhoneBook::addContact(void)
{
	std::string	input;

	input = getInput("First Name: ");
	while (input.empty())
		input = getInput("First Name: ");
	this->_contacts[this->_index].setFirstName(input);

	input = getInput("Last Name: ");
	while (input.empty())
		input = getInput("Last Name: ");
	this->_contacts[this->_index].setLastName(input);

	input = getInput("Nickname: ");
	while (input.empty())
		input = getInput("Nickname: ");
	this->_contacts[this->_index].setNickname(input);

	input = getInput("Phone Number: ");
	while (input.empty())
		input = getInput("Phone Number: ");
	this->_contacts[this->_index].setPhoneNumber(input);

	input = getInput("Darkest Secret: ");
	while (input.empty())
		input = getInput("Darkest Secret: ");
	this->_contacts[this->_index].setDarkestSecret(input);

	this->_index = (this->_index + 1) % 8;
	if (this->_totalContacts < 8)
		this->_totalContacts++;
	std::cout << "Contact added successfully!" << std::endl;
}

std::string	PhoneBook::_truncate(std::string str) const
{
	if (str.length() > 10)
		return (str.substr(0, 9) + ".");
	return (str);
}

void	PhoneBook::_displayContact(int index) const
{
	std::cout << "First Name: " << this->_contacts[index].getFirstName() << std::endl;
	std::cout << "Last Name: " << this->_contacts[index].getLastName() << std::endl;
	std::cout << "Nickname: " << this->_contacts[index].getNickname() << std::endl;
	std::cout << "Phone Number: " << this->_contacts[index].getPhoneNumber() << std::endl;
	std::cout << "Darkest Secret: " << this->_contacts[index].getDarkestSecret() << std::endl;
}

void	PhoneBook::searchContact(void) const
{
	int	index;

	if (this->_totalContacts == 0)
	{
		std::cout << "PhoneBook is empty!" << std::endl;
		return ;
	}
	std::cout << std::setw(10) << "Index" << "|";
	std::cout << std::setw(10) << "First Name" << "|";
	std::cout << std::setw(10) << "Last Name" << "|";
	std::cout << std::setw(10) << "Nickname" << std::endl;
	for (int i = 0; i < this->_totalContacts; ++i)
	{
		std::cout << std::setw(10) << i << "|";
		std::cout << std::setw(10) << this->_truncate(this->_contacts[i].getFirstName()) << "|";
		std::cout << std::setw(10) << this->_truncate(this->_contacts[i].getLastName()) << "|";
		std::cout << std::setw(10) << this->_truncate(this->_contacts[i].getNickname()) << std::endl;
	}
	std::cout << "Enter index: ";
	std::cin >> index;
	if (std::cin.fail() || index < 0 || index >= this->_totalContacts)
	{
		std::cin.clear();
		std::cin.ignore(10000, '\n');
		std::cout << "Invalid index!" << std::endl;
		return ;
	}
	std::cin.ignore(10000, '\n');
	this->_displayContact(index);
}
