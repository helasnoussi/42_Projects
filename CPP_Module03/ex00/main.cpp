#include "ClapTrap.hpp"

int main()
{
    ClapTrap clap1("Clap1");
    ClapTrap clap2("Clap2");

    clap1.attack("Clap2");
    clap2.takeDamage(clap1.getAttackDamage());

    clap2.beRepaired(5);

    return 0;
}
