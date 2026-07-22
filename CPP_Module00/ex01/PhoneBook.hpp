#ifndef PHONEBOOK_HPP
# define PHONEBOOK_HPP

# include "Contact.hpp"

class	PhoneBook
{
	public:
		PhoneBook(void);
		~PhoneBook(void);

		void	addContact(void);
		void	searchContact(void) const;

	private:
		Contact	_contacts[8];
		int		_index;
		int		_totalContacts;

		std::string	_truncate(std::string str) const;
		void		_displayContact(int index) const;
};

#endif 