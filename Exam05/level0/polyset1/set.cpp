
#include "set.hpp"

set::set(searchable_bag& s_bag) : bag(s_bag) {}
set::~set () {}
bool set::has(int value) const {
    return bag.has(value);  
}

void set::insert(int value) {
    if (!bag.has(value)) {
        bag.insert(value);
    }
}
void set::insert(int *arr, int n) {
    for (int i = 0; i < n; i++)
    {
        if(!bag.has(arr[i]))
        {
            bag.insert(arr[i]);
        }
    }
}
void set::print() const {
    bag.print();
}
void set::clear() {
    bag.clear();
}
const searchable_bag& set::get_bag()  {
    return this->bag;
}
