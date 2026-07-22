#pragma once
#include "searchable_bag.hpp"
#include <iostream>

class set : public searchable_bag {
    private:
        searchable_bag& bag;
    public:
        set(searchable_bag& s_bag);
        ~set();
        bool has(int value) const;
        void insert(int value);
        void insert(int *arr, int n);
        void print() const;
        void clear();
        const searchable_bag& get_bag();     
};