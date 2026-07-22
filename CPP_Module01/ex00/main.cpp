#include "Zombie.hpp"

int	main(int argc, char **argv)
{
    Zombie	*heap_zombie;
    std::string	heap_name;
    std::string	stack_name;

    if (argc > 1)
    {
        heap_name = argv[1];
        stack_name = heap_name + "_chump";
    }
    else
    {
        heap_name = "HeapZombie";
        stack_name = "StackZombie";
    }

    heap_zombie = newZombie(heap_name);
    heap_zombie->announce();
    randomChump(stack_name);
    delete heap_zombie;
    return (0);
}





