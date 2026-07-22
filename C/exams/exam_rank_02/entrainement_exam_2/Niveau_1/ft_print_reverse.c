#include <unistd.h>

void	ft_putchar(char c)
{
	write(1, &c, 1);
}
char	*print_reverse(char *str)
{
	int	len;

	len = 0;
	// Trouver la longueur de la chaîne
	while (str[len])
		len++;
	// Afficher en partant de la fin
	while (len > 0)
	{
		len--;
		ft_putchar(str[len]);
	}
	return (str);
}

int	main(void)
{
	char str[] = "bonjour";
	print_reverse(str); // => ruojnob
	ft_putchar('\n');
	return (0);
}
