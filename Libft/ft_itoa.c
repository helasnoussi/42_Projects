/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 21:12:35 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/15 14:09:01 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	get_length(int n)
{
	int	len;

	len = 0;
	if (n <= 0)
		len = 1;
	while (n)
	{
		len++;
		n /= 10;
	}
	return (len);
}

char	*ft_itoa(int n)
{
	int		len;
	long	num;
	char	*str;

	num = n;
	len = get_length(n);
	str = (char *)malloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	str[len] = '\0';
	if (num < 0)
	{
		str[0] = '-';
		num = -num;
	}
	if (num == 0)
		str[0] = '0';
	while (num > 0)
	{
		str[--len] = (num % 10) + '0';
		num /= 10;
	}
	return (str);
}

/*
int	main(void)
{
	int		values[] = {0, 122, -240, -2147483648, 2147483647};
	size_t	size;
	char	*str;

	size = sizeof(values) / sizeof(values[0]);
	for (size_t i = 0; i < size; i++)
	{
		str = ft_itoa(values[i]);
		if (str)
		{
			printf("ft_itoa(%d) = \"%s\"\n", values[i], str);
			free(str);
		}
		else
		{
			printf("ft_itoa(%d) echec(erreur allocation memoire)\n",values[i]);
		}
	}
	return (0);
}

int	main(int argc, char **argv)
{
	int		n;
	char	*s;

	(void)argc;
	n = get_length(atoi(argv[1]));
	printf("%d\n",n);
	s = ft_itoa(atoi(argv[1]));
	printf("%s", s);
}
*/
