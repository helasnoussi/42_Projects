#include <stdio.h>

int	ft_atoi_base(const char *str, int str_base)
{
	int	i;
	int	sign;
	int	result;
	int	digit;

	i = 0;
	sign = 1;
	result = 0;
	// Validation de la base
	if (str_base < 2 || str_base > 16)
		return (0);
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))// Ignorer les espaces
		i++;
	// Gestion du signe (+ et -)
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i])
	{
		// Calculer la valeur du chiffre
		if (str[i] >= '0' && str[i] <= '9')
			digit = str[i] - '0';
		else if (str[i] >= 'A' && str[i] <= 'F')
			digit = str[i] - 'A' + 10;
		else if (str[i] >= 'a' && str[i] <= 'f')
			digit = str[i] - 'a' + 10;
		else
			break ;
		// Vérifier si le chiffre est valide pour cette base
		if (digit >= str_base)
			break ;
		result = result * str_base + digit;
		i++;
	}
	return (result * sign);
}

int	main(void)
{
	// Tests avec différentes bases
	printf("Base 10: ft_atoi_base(\"123\", 10) = %d\n", ft_atoi_base("123",
			10));
	printf("Base 16: ft_atoi_base(\"FF\", 16) = %d\n", ft_atoi_base("FF", 16));
	printf("Base 16: ft_atoi_base(\"ff\", 16) = %d\n", ft_atoi_base("ff", 16));
	printf("Base 2: ft_atoi_base(\"1010\", 2) = %d\n", ft_atoi_base("1010", 2));
	printf("Base 8: ft_atoi_base(\"77\", 8) = %d\n", ft_atoi_base("77", 8));
	printf("Négatif: ft_atoi_base(\"-123\", 10) = %d\n", ft_atoi_base("-123",
			10));
	printf("Avec +: ft_atoi_base(\"+42\", 10) = %d\n", ft_atoi_base("+42", 10));
	printf("Caractère invalide: ft_atoi_base(\"12G\", 16) = %d\n",
		ft_atoi_base("12G", 16));
	printf("Base invalide: ft_atoi_base(\"123\", 1) = %d\n", ft_atoi_base("123",
			1));

	return (0);
}
