/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 16:55:49 by smarceny          #+#    #+#             */
/*   Updated: 2025/10/02 14:11:52 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n && (s1[i] || s2[i]))
	{
		if (s1[i] != s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		i++;
	}
	return (0);
}
/*
int	main(void)
{
		//strncmp
		printf("TEST 1: %d | %d ", 
		ft_strncmp("a", "z", 4), strncmp("a", "z", 4));
		printf("TEST 1 (bis): %d | %d ", 
		ft_strncmp("a", "b", 3), strncmp("a", "b", 3));
		printf("TEST 2: %d | %d ", 
		ft_strncmp("abc", "abh", 2), strncmp("abc", "abh", 2));
		printf("TEST 3: %d | %d ", 
		ft_strncmp("", "", 3), strncmp("", "", 3));
		printf("\n==============================\n");
}
*/