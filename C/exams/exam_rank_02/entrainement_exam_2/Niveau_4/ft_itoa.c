// nbr = -12
// res = "-12"
#include "stdlib.h"

int	ft_count_len(long nbr)
{
	int	i;

	i = 0;
	if (nbr <= 0)
		i++;
	while (nbr != 0)
	{
		nbr = nbr / 10;
		i++;
	}
	return (i);
}

char	*ft_itoa(int nbr)
{
	int i;
	int len;
	long num;
	char *res;

	num = nbr;
	len = ft_count_len(num);
	res = (char *)malloc(len + 1);
	if (!res)
		return (NULL);
	res[len] = '\0';
	i = len - 1;
	if (num < 0)
	{
		res[0] = '-';
		num = -num;
	}
    if (num == 0)
    {
        res[i] = '0';
        return (res);
    }
	while (num > 9)
	{
		res[i] = num % 10 + '0';
		num = num / 10;
		i--;
	}
	res[i] = num + '0';
	return (res);
}

#include <stdio.h>

int	main(void)
{
	int nb;
	char *res;

	nb = 0;
	res = ft_itoa(nb);
	printf("%s\n", res);
	return (0);
}
