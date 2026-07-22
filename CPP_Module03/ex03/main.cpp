#include "DiamondTrap.hpp"

int main()
{
    DiamondTrap diamond("Diamond");

    diamond.attack("Target1");
    diamond.takeDamage(30);
    diamond.beRepaired(15);
    diamond.highFivesGuys();
    diamond.guardGate();
    diamond.whoAmI();
    return 0;
}

