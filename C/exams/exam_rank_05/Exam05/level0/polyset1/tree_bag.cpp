#include "tree_bag.hpp"
#include <iostream>

tree_bag::tree_bag() { // Default constructor
	tree = NULL; // Initialize the tree pointer to NULL
}

tree_bag::tree_bag(const tree_bag &src) {// Copy constructor
	tree = copy_node(src.tree);// Create a deep copy of the source tree using the copy_node helper function
}

tree_bag::~tree_bag() {// Destructor
	destroy_tree(tree);// Recursively destroy the tree using the destroy_tree helper function
}

tree_bag &tree_bag::operator=(const tree_bag &src) {//
	if (this != &src) {
		destroy_tree(tree);// Destroy the existing tree to prevent memory leaks
		tree = copy_node(src.tree);// Create a deep copy of the source tree using the copy_node helper function
	}
	return *this;// Return a reference to the current object to allow for chained assignments
}

tree_bag::node *tree_bag::extract_tree() {// getter Return the current tree and set the internal tree pointer to NULL
	node *temp = tree; // Store the current tree in a temporary variable
	tree = NULL; // Set the internal tree pointer to NULL to indicate that the tree has been extracted
	return temp; // Return the extracted tree
}

void tree_bag::set_tree(node *new_tree) { // setter Set the internal tree pointer to a new tree, first destroying the existing tree to prevent memory leaks
	destroy_tree(tree); // Destroy the existing tree to prevent memory leaks
	tree = new_tree; // Set the internal tree pointer to the new tree
}

void tree_bag::insert(int item) { // Insert a single integer into the tree bag
	node *new_node = new node;// Create a new node to hold the item being inserted
	new_node->value = item; // Set the value of the new node to the item being inserted
	new_node->l = NULL; // Initialize the left child pointer of the new node to NULL
	new_node->r = NULL;// Initialize the right child pointer of the new node to NULL
	
	if (tree == NULL) { // If the tree is empty, set the new node as the root of the tree
		tree = new_node; // Set the new node as the root of the tree
	}
	else {
		node *current = tree;// Start at the root of the tree and traverse to find the correct position for the new node
		while (true) {// Loop indefinitely until the new node is inserted into the correct position in the tree
			if (item < current->value) {// If the item being inserted is less than the value of the current node, go to the left subtree
				if (current->l == NULL) { // If the left child of the current node is NULL, insert the new node here
					current->l = new_node;// Set the left child of the current node to the new node
					break;
				} else { // If the left child of the current node is not NULL, move to the left child and continue searching for the correct position
					current = current->l;
				}
			} else if (item > current->value) {// If the item being inserted is greater than the value of the current node, go to the right subtree
				if (current->r == NULL) { // If the right child of the current node is NULL, insert the new node here
					current->r = new_node; // Set the right child of the current node to the new node
					break;
				} else {
					current = current->r; // If the right child of the current node is not NULL, move to the right child and continue searching for the correct position
				}
			} else {
				delete new_node;// If the item being inserted is equal to the value of the current node, do not insert it (no duplicates allowed) and break out of the loop
				break;
			}
		}
	}
}

void tree_bag::insert(int *items, int count) {// Insert multiple integers from an array into the tree bag
	for (int i = 0; i < count; i++) {
		insert(items[i]);
	}
}

void tree_bag::print() const { // Print the contents of the tree bag using an in-order traversal
	print_node(tree);
	std::cout << std::endl;
}

void tree_bag::clear() {// Clear the tree bag by destroying the existing tree and setting the tree pointer to NULL
	destroy_tree(tree);// Destroy the existing tree to free memory
	tree = NULL;// Set the tree pointer to NULL to indicate that the tree bag is now empty
}

// defined as static functions in the class
void tree_bag::destroy_tree(node *current) { // Helper function to recursively destroy the tree
	if (current != NULL) {
		destroy_tree(current->l);
		destroy_tree(current->r);
		delete current;
	}
}

void tree_bag::print_node(node *current) {// Helper function to recursively print the tree using an in-order traversal
	if (current != NULL) {
		print_node(current->l);
		std::cout << current->value << " ";
		print_node(current->r);
	}
}

tree_bag::node *tree_bag::copy_node(node *current) {// Helper function to recursively copy the tree
	if (current == NULL) {
		return NULL;
	} else {
		node *new_node = new node;
		new_node->value = current->value;
		new_node->l = copy_node(current->l);
		new_node->r = copy_node(current->r);
		return new_node;
	}
}