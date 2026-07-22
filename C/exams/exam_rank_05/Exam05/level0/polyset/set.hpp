
#pragma once
#include "searchable_bag.hpp"

class set
{
	private:
		searchable_bag& bag;
	public:
		set(searchable_bag& s_bag);// Initialize the set with a reference to a searchable_bag    
		bool has(int value) const;// Check if the value exists in the set by calling the has method of the underlying bag
		void insert (int value);// Insert a value into the set only if it does not already exist
		void insert (int *arr, int n); // arr: pointer to the array, n: number of elements; Insert elements from an array into the set
		void print() const;// Print the contents of the set
		void clear();
		const searchable_bag& get_bag();// Return a const reference to the underlying searchable_bag;Check if the set contains a specific value by calling the has method of the underlying bag
		~set();

};


 