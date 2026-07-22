#include <unistd.h>

int	main(int ac, char **av)
{
	int	i;
	int	flag;

	i = 0;
	flag = 0;
	if (ac == 2)
	{
		while (av[1][i] == ' ' || av[1][i] == '\t')
			i++;
		while (av[1][i])
		{
			if (av[1][i] == ' ' || av[1][i] == '\t')
				flag = 1;
			if (av[1][i] != ' ' && av[1][i] != '\t')
			{
				if (flag)
				{
					write(1, " ", 1);
					flag = 0;
				}
				write(1, &av[1][i], 1);
			}
			i++;
		}
	}
	write(1, "\n", 1);
	return (0);
}

#include <unistd.h>

int	is_space(char c)
{
	if (c <= 32)
		return (1);
	return (0);
}

int	main(int argc, char **argv)
{
	int i = 0;
	int flag = 0;
	if (argc == 2)
	{
		while (is_space(argv[1][i]))
			i++;
		while (argv[1][i])
		{
			if (is_space(argv[1][i]))
				flag = 1;
		    if (!is_space(argv[1][i]))
		    {
			    if (flag)
                    write(1, " ", 1);
                flag = 0;
				write(1, &argv[1][i], 1);
		    }
		    i++;
	    }
    }
	write(1, "\n", 1);
	return (0);
}
