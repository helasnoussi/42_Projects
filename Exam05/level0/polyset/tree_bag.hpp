#pragma once

#include "bag.hpp"

class tree_bag : virtual public bag {
protected:
	// Binary tree node structure
	struct node { // Define a node structure for the binary tree
	  node *l;// Pointer to the left child
	  node *r;// Pointer to the right child
	  int value;// Value stored in the node
	};

	node *tree; // root node

public:
	tree_bag();// Default constructor
	tree_bag(const tree_bag&);// Copy constructor
	tree_bag  &operator=(const tree_bag &);// Assignment operator
	~tree_bag();// Destructor

	node *extract_tree(); // getter
	void set_tree(node *); // setter

	virtual void insert(int); // Insert a single integer into the tree bag
	virtual void insert(int *array, int size);// Insert multiple integers from an array into the tree bag
	virtual void print() const;// Print the contents of the tree bag
	virtual void clear();// Clear the tree bag, removing all elements

private:
	static void destroy_tree(node *); // Helper function to recursively destroy the tree
	static void print_node(node *);// Helper function to recursively print the tree
	static node *copy_node(node *); // Helper function to recursively copy the tree
};