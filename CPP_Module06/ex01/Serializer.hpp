
#pragma once
#include <stdint.h>

class Data
{
    public:
        Data() {}
        ~Data() {}
        Data(const Data& other) { (void)other; }
        Data& operator=(const Data& other) { (void)other; return *this; }
};

class Serializer
{
    private:
        Serializer();
        ~Serializer();
        Serializer(const Serializer& other);
        Serializer& operator=(const Serializer& other);

    public:
        static uintptr_t serialize(Data* ptr);
        static Data* deserialize(uintptr_t raw);
};