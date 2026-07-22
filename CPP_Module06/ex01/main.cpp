#include "Serializer.hpp"
#include <iostream>

int main()
{
    Data* data = new Data();
    uintptr_t raw = Serializer::serialize(data);
    Data* deserializedData = Serializer::deserialize(raw);

    std::cout << "Original Data pointer: " << data << std::endl;
    std::cout << "Serialized uintptr_t: " << raw << std::endl;
    std::cout << "Deserialized Data pointer: " << deserializedData << std::endl;

    delete data;
    return 0;
}