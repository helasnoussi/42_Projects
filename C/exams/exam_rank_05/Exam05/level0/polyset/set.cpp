#include "set.hpp"
#include "searchable_array_bag.hpp"

set::set(searchable_bag& s_bag) : bag(s_bag) // Initialize the set with a reference to a searchable_bag
{

}

bool set::has(int value) const // Check if the value exists in the set by calling the has method of the underlying bag
{
	return(bag.has(value));
}

void set::insert (int value) // Insert a value into the set only if it does not already exist
{
	if(!(this->has(value)))
		bag.insert(value);
}

void set::insert (int *arr, int n) // Insert elements from an array into the set
{
	for(int i = 0; i < n; i++)
	{
		this->insert(arr[i]);
	}
}

void set::print() const
{
	bag.print();
}

void set::clear()
{
	bag.clear();
}

const searchable_bag& set::get_bag() // Return a const reference to the underlying searchable_bag
{
	return(this->bag);
}

set::~set()
{

}