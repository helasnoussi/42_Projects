/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 12:51:33 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/15 18:01:38 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	const unsigned char	*str1;
	const unsigned char	*str2;
	size_t				i;

	i = 0;
	str1 = (const unsigned char *)s1;
	str2 = (const unsigned char *)s2;
	while (i < n)
	{
		if (str1[i] != str2[i])
			return (str1[i] - str2[i]);
		i++;
	}
	return (0);
}
/*
DESCRIPTION :
The function ft_memcmp compares the first n bytes of the memory areas
s1 and s2. The bytes are interpreted as unsigned char.
RETURN VALUE :
An integer less than, equal to, or greater than zero if the first
n bytes of s1 is found to be less than, equal to, or greater than the
first n bytes of s2. Zero if n is equal to zero.

#include <stdio.h>
#include <stdlib.h>
int main()
{
    printf("%d\n", ft_memcmp("belle", "etoile", 6));
    printf("%d", memcmp("folle", "etoile", 6));
    return 0;
}
*/
