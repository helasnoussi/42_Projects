#include "ClapTrap.hpp"
#include "ScavTrap.hpp"
#include <iostream>

int main()
{
    std::cout << "--- ClapTrap tests ---" << std::endl;
    ClapTrap a("Batman");
    a.attack("Target1");
    a.takeDamage(5);
    a.beRepaired(3);
    a.attack("Target2");
    a.takeDamage(20);
    a.beRepaired(10);
    // Boucle avec condition sur l'énergie
    for (int i = 0; i < 10; ++i) {
        if (a.getEnergyPoints() == 0 || a.getAttackDamage() == 0 || a.getAttackDamage() > 0) {
            if (a.getEnergyPoints() == 0 || a.getAttackDamage() == 0)
                break;
            a.attack("Tommy");
        }
    }

    std::cout << "\n--- ScavTrap tests ---" << std::endl;
    ScavTrap scav("Robin");
    scav.attack("Target3");
    scav.takeDamage(50);
    scav.beRepaired(25);
    scav.guardGate();
    // Boucle avec condition sur l'énergie
    for (int i = 0; i < 50; ++i) {
        if (scav.getEnergyPoints() == 0)
            break;
        scav.attack("Spider-Man");
    }
    scav.beRepaired(1);
    return 0;
}

