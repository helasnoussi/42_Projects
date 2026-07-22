#include "Zombie.hpp"

Zombie* zombieHorde(int N, std::string name) {
    if (N <= 0) {
        return NULL;
    }

    Zombie* horde = new Zombie[N];
    for (int index = 0; index < N; ++index) {
        horde[index].setName(name);
    }
    return horde;
}
