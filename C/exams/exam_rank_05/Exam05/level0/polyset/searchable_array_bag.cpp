
#include "searchable_array_bag.hpp"

searchable_array_bag::searchable_array_bag()//
{

}

searchable_array_bag::searchable_array_bag(const searchable_array_bag& source) : array_bag(source)// Copy constructor that initializes the base class (array_bag) with the source object to create a deep copy of the data
{

}

searchable_array_bag& searchable_array_bag::operator=(const searchable_array_bag& source)// Assignment operator
{
	if(this != &source)
	{
		array_bag::operator=(source);
	}
	return(*this);
}

bool searchable_array_bag::has(int value) const
{
	for(int i = 0; i < this->size; i++)// Check if the value exists in the bag by iterating through the data array
	{
		if(this->data[i] == value)// If the value is found, return true
			return (true);
	}
	return(false);
}

searchable_array_bag::~searchable_array_bag()// Destructor
{

}
