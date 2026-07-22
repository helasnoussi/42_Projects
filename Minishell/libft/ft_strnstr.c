/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 11:46:47 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/08 14:59:23 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	p;
	size_t	x;

	i = 0;
	if (little[0] == '\0')
		return ((char *)big);
	while (big[i] && i < len)
	{
		p = 0;
		x = i;
		while (little[p] && big[i + p] == little[p] && x < len)
		{
			x++;
			p++;
		}
		if (little[p] == '\0')
			return ((char *)&big[i]);
		i++;
	}
	return (0);
}

/*
#include <stdio.h>
int	main(void)
{
	//const char *big = "abcdefghijklmnopqrstuvwxyz";
	const char *little = "e";
	//size_t len = 5;

    //MY FUNC
    printf("%s\n", ft_strnstr(little, little, 4));
    //printf("%s\n", ft_strnstr(big, little, 10));
}
*/