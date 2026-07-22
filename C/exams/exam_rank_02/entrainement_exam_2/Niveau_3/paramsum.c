
#include <unistd.h>

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_putnbr(int n)
{
	if (n > 9)
	{
		ft_putnbr(n / 10);
		ft_putnbr(n % 10);
	}
	else
		ft_putchar(n + '0');
}

int	main(int argc, char **argv)
{
	(void)argv;

	int i = 0;
	if (i <= argc)
	{
		ft_putnbr(argc - 1);
		i++;
	}
	else
		write(1, "0\n", 2);
	write(1, "\n", 1);
	return (0);
}
