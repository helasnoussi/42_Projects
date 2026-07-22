#include "FragTrap.hpp"

int main() {
    FragTrap frag("FRAG");

    frag.attack("target FANCYGIRL");
    frag.takeDamage(20);
    frag.beRepaired(10);
    frag.highFivesGuys();

    return 0;
}
