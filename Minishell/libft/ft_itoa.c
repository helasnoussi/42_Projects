/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 12:31:01 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/12 11:41:52 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	get_max(int n)
{
	int	max;

	max = 0;
	if (n == 0)
		return (1);
	if (n < 0)
		max += 1;
	while (n != 0)
	{
		n /= 10;
		max += 1;
	}
	return (max);
}

static void	rev_char_tab(char *str, int max, int i)
{
	char	swap;

	if (i == 0)
	{
		while (str[i] && i < max / 2)
		{
			swap = str[i];
			str[i] = str[max - 1 - i];
			str[max - 1 - i] = swap;
			i++;
		}
	}
	else
	{
		while (str[i] && i <= max / 2)
		{
			swap = str[i];
			str[i] = str[max - i];
			str[max - i] = swap;
			i++;
		}
	}
}

static char	*fill(char *str, int n, int max)
{
	int	i;

	i = 0;
	if (n == 0)
	{
		str[0] = '0';
		str[1] = '\0';
		return (str);
	}
	if (n < 0)
	{
		i += 1;
		str[0] = '-';
	}
	while (i < max)
	{
		if (n < 0)
			str[i] = (n % 10) * -1 + 48;
		else
			str[i] = (n % 10) + 48;
		n /= 10;
		i++;
	}
	str[i] = '\0';
	return (str);
}

char	*ft_itoa(int n)
{
	char	*str;
	int		max;
	int		sign;

	sign = 0;
	if (n < 0)
		sign = 1;
	max = get_max(n);
	str = malloc ((max + 1) * sizeof(char));
	if (!str)
		return (NULL);
	fill(str, n, max);
	if (n != 0)
		rev_char_tab(str, max, sign);
	return (str);
}

/* 
#include <stdio.h>
int main(void)
{
	printf("%s\n", ft_itoa(0));
} */