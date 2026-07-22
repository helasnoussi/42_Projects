#include "Zombie.hpp"

int main() {
	const int count = 10;
	Zombie* horde = zombieHorde(count, "white Walker");

	if (horde == NULL) {
		std::cerr << "Failed to create zombie horde." << std::endl;
		return 1;
	}

	for (int index = 0; index < count; ++index) {
		horde[index].announce();
	}

	delete[] horde;

	Zombie* emptyHorde = zombieHorde(0, "Nobody");
	if (emptyHorde == NULL) {
		std::cout << "Edge case test (N <= 0): OK" << std::endl;
	} else {
		std::cerr << "Edge case test (N <= 0): FAILED" << std::endl;
		delete[] emptyHorde;
		return 1;
	}

	return 0;
}

