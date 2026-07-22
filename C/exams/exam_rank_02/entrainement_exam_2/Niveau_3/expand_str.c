#include <stdio.h>
#include <unistd.h>

int	main(int argc, char **argv)
{
	int i;

	i = 0;
	if (argc == 2)
	{
		while (argv[1][i] == ' ' || argv[1][i] == '\t')
			i++;
		while (argv[1][i])
		{
			if (argv[1][i] != ' ' && argv[1][i] != '\t')
				write(1, &argv[1][i], 1);
			if (argv[1][i] == ' ' && argv[1][i + 1] != ' ' && argv[1][i
				+ 1] != '\t' && argv[1][i + 1] != '\0')
				write(1, "   ", 3);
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
                    write(1, "   ", 3);
                flag = 0;
				write(1, &argv[1][i], 1);	
			}
			i++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
