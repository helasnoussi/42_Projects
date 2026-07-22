
#pragma once
#include "array_bag.hpp"
#include "searchable_bag.hpp"
#include <iostream>

class searchable_array_bag : virtual public array_bag, virtual public searchable_bag {

public:
    searchable_array_bag ();
    ~searchable_array_bag ();
    searchable_array_bag(const searchable_array_bag& source);
    searchable_array_bag& operator=(const searchable_array_bag& source);
    bool has(int value) const;
};