
#include "searchable_tree_bag.hpp"
#include <cstddef> // for NULL

searchable_tree_bag::searchable_tree_bag() // Default constructor
{

}

searchable_tree_bag::searchable_tree_bag(const searchable_tree_bag& source) : tree_bag(source)// Copy constructor
{

}

searchable_tree_bag& searchable_tree_bag::operator=(const searchable_tree_bag& source)// Assignment operator
{
	if(this != &source)
	{
		tree_bag::operator=(source);
	}
	return(*this);
}

bool searchable_tree_bag::search(node* node, const int value) const //Helper function to recursively search for a value in the tree
{
	if(node == NULL) // If the current node is NULL, the value is not found in the tree, return false
		return(false);
	if(node->value == value) // If the value of the current node matches the value being searched for, return true
		return(true);
	else if(value < node->value)// If the value being searched for is less than the value of the current node, search the left subtree
	{
		return(search(node->l, value));
	}
	else
		return(search(node->r, value));
}

bool searchable_tree_bag::has(int value) const // Check if the item exists in the bag by calling the search helper function with the root of the tree
{
	return(search(this->tree, value)); // Call the search helper function with the root of the tree to check if the value exists in the bag
}

searchable_tree_bag::~searchable_tree_bag() // Destructor
{

}