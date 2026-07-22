
#pragma once
#include <algorithm>
#include <iterator>
#include <stdexcept>

template <typename Container>
typename Container::iterator easyfind(Container& container, const typename Container::value_type& value) {
    typename Container::iterator it = std::find(container.begin(), container.end(), value);
    if (it == container.end()) {
        throw std::runtime_error("Value not found in container");
    }
    return it;
}
