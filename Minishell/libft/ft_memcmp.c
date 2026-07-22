/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 15:38:31 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/08 15:24:15 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	size_t	i;

	i = 0;
	if (n == 0)
		return (0);
	while (i < n)
	{
		if (((unsigned char *)s1)[i] != ((unsigned char *)s2)[i])
			return (((unsigned char *)s1)[i] - ((unsigned char *)s2)[i]);
		i++;
	}
	return (0);
}
/*
#include <stdio.h>
int	main(void)
{
	printf("TEST 1: %d | %d ", 
		ft_memcmp("a", "z", 4), memcmp("a", "z", 4));
		printf("TEST 1 (bis): %d | %d ", 
		ft_memcmp("a", "b", 3), memcmp("a", "b", 3));
		printf("TEST 2: %d | %d ", 
		ft_memcmp("abc", "abh", 2), memcmp("abc", "abh", 2));
		printf("TEST 3: %d | %d ", 
		ft_memcmp("", "", 3), memcmp("", "", 3));
		printf("\n==============================\n");
}
*/
