/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 18:20:14 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/06 18:00:18 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_atoi(const char *nptr)
{
	int	sign;
	int	i;
	int	result;

	result = 0;
	i = 0;
	sign = 1;
	while (nptr[i] == ' ' || (nptr[i] >= 9 && nptr[i] <= 13))
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			sign *= -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		result = result * 10 + (nptr[i] - 48);
		i++;
	}
	return (result * sign);
}

/*
#include <stdlib.h>
#include <stdio.h>
int	main(void)
{
	//REAL FUNC
	printf("%d\n", atoi("  -42"));
	printf("%d\n", atoi(" -42"));
	printf("%d\n", atoi("+++++42"));
	printf("%d\n", atoi("-+42"));
	printf("%d\n", atoi("--42"));
	printf("%d\n", atoi("42abc"));
	printf("%d\n", atoi("abc42"));
	printf("%d\n", atoi("+42"));
	printf("%d\n", atoi("-42"));
	printf("%d\n", atoi("\007 8"));
	printf("==========================\n");
	//MY FUNC
	printf("%d\n", ft_atoi("  -42"));
	printf("%d\n", ft_atoi(" -42"));
	printf("%d\n", ft_atoi("+++++42"));
	printf("%d\n", ft_atoi("-+42"));
	printf("%d\n", ft_atoi("--42"));
	printf("%d\n", ft_atoi("42abc"));
	printf("%d\n", ft_atoi("abc42"));
	printf("%d\n", ft_atoi("+42"));
	printf("%d\n", ft_atoi("-42"));
	printf("%d\n", ft_atoi("\006 8"));
}
*/
