#include <unistd.h>
#include <stdio.h>

void    rstr_capitalizer(char *str)
{
    int i;
    
    i = 0;
    while (str[i])
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
            str[i] +=32;
        if (str[i] >= 'a' && str[i] <= 'z' &&  (str[i + 1] == ' ' || str[i + 1] == '\t' || str[i + 1] == '\0'))
            str[i] -=32;
        write(1, &str[i], 1);
        i++;        
    }
}

int	main(int argc, char **argv)
{
	int i;

	i = 1;
	if (argc == 1)
		write(1, "\n", 1);
	else
	{
		while (i < argc)
		{
			rstr_capitalizer(argv[i]);
			write(1, "\n", 1);
			i++;
		}
	}
	return (0);
}
#include <unistd.h>

int	ft_is_space(char c)
{
	if (c <= 32)
		return (1);
	return (0);
}

void	rstr_capitalizer(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] >= 'A' && str[i] <= 'Z')
			str[i] += 32;
		if ((str[i] >= 'a' && str[i] <= 'z') && ft_is_space(str[i + 1]))
			str[i] -= 32;
		write(1, &str[i], 1);
		i++;
	}
}

int	main(int argc, char **argv)
{
	int i = 1;

	if (argc == 1)
		write(1, "\n", 1);
	else
	{
		while (i < argc)
		{
			rstr_capitalizer(argv[i]);
			write(1, "\n", 1);
			i++;
		}
	}
}

