#pragma once

class bag {
public:
    virtual ~bag() {}   
    virtual void insert(int) = 0;
    virtual void insert(int *, int) = 0; // arr: pointer to the array, n: number of elements
    virtual void print() const = 0;
    virtual void clear() = 0;
};  
