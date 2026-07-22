
#pragma once
#include "array_bag.hpp"
#include "searchable_bag.hpp"

class searchable_array_bag : virtual public array_bag, virtual public searchable_bag
{
 public:
    searchable_array_bag();// Default constructor
    searchable_array_bag(const searchable_array_bag &source);// Copy constructor
    searchable_array_bag &operator=(const searchable_array_bag &source);// Assignment operator
    bool has(int) const;// Check if the item exists in the bag
    ~searchable_array_bag();// Destructor

};
