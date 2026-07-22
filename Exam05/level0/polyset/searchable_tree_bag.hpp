#pragma once
#include "tree_bag.hpp"
#include "searchable_bag.hpp"

class searchable_tree_bag : public tree_bag, public searchable_bag
{
	private:
		bool search(node* node, const int value) const;//Helper function to recursively search for a value in the tree
	public:
		searchable_tree_bag();// Default constructor
		searchable_tree_bag(const searchable_tree_bag& source);// Copy constructor
		searchable_tree_bag& operator=(const searchable_tree_bag& source);
		bool has(int value) const;// Check if the item exists in the bag by calling the search helper function
		~searchable_tree_bag();// Destructor
};


