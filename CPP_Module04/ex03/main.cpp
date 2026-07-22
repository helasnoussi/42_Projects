
#include "AMateria.hpp"
#include "ICharacter.hpp"
#include "IMateriaSource.hpp"
#include "Cure.hpp"
#include "Ice.hpp"
#include "Character.hpp"
#include "MateriaSource.hpp"

int main() {
    IMateriaSource* src = new MateriaSource(); //src est un pointeur vers une instance de MateriaSource, qui implémente l'interface IMateriaSource
    AMateria* learn;

    learn = new Ice(); //learn est un pointeur vers une instance de Ice, qui est une classe dérivée de AMateria
    src->learnMateria(learn); //learn la materia "ice" dans le src, donc le src peut créer des materias de type "ice"
    delete learn;
    learn = new Cure(); //learn est un pointeur vers une instance de Cure, qui est une classe dérivée de AMateria
    src->learnMateria(learn); //learn la materia "cure" dans le src, donc le src peut créer des materias de type "cure"
    delete learn;

    ICharacter* me = new Character("me"); //me est un pointeur vers une instance de Character, qui implémente l'interface ICharacter, et qui a pour nom "me"
    AMateria* tmp; //tmp est un pointeur vers une AMateria, qui va recevoir le résultat de la création d'une materia à partir du type "ice" ou "cure"

    tmp = src->createMateria("ice");
    me->equip(tmp); //equip la materia "ice" dans le slot 0 de me
    tmp = src->createMateria("cure");
    me->equip(tmp); //equip la materia "cure" dans le slot 1 de me

    ICharacter* bob = new Character("bob"); //bob est un pointeur vers une instance de Character, qui implémente l'interface ICharacter, et qui a pour nom "bob"
    me->use(0, *bob); //utilisateur :me utilise la materia du slot 0 sur bob, donc bob reçoit les effets de la materia "ice"
    me->use(1, *bob); //utilisateur :me utilise la materia du slot 1 sur bob, donc bob reçoit les effets de la materia "cure"

    std::cout << "--- unequip/floor test ---" << std::endl;
    AMateria* floor = src->createMateria("ice");
    me->equip(floor); //equip la materia "ice" dans le slot 2 de me
    me->unequip(2); //unequip la materia du slot 2 de me, mais ne la delete pas, donc elle est toujours allouée et peut être utilisée
    me->use(2, *bob); //utilisateur :me utilise la materia du slot 2 sur bob, mais le slot 2 est vide, donc rien ne se passe
    me->use(42, *bob); //utilisateur :me utilise la materia du slot 42 sur bob, mais le slot 42 n'existe pas, donc rien ne se passe
    me->unequip(42); //utilisateur :me unequip la materia du slot 42, mais le slot 42 n'existe pas, donc rien ne se passe

    delete bob;
    delete me;
    delete floor;
    delete src;

    return 0;
}