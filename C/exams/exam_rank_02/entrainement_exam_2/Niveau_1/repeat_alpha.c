#include <unistd.h>

void	repeat_alpha(char *str)
{
	int	i;
	int	n;

	i = 0;
	while (str[i])
	{
		if (str[i] >= 'a' && str[i] <= 'z')
			n = str[i] - 'a' + 1;
		else if (str[i] >= 'A' && str[i] <= 'Z')
			n = str[i] - 'A' + 1;
		else
			n = 1;
		while (n--)
			write(1, &str[i], 1);
		i++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		repeat_alpha(argv[1]);
	write(1, "\n", 1);
	return (0);
}
