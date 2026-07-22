/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:00:49 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/01 16:12:21 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*cast;

	i = 0;
	cast = (unsigned char *)s;
	while (i < n)
	{
		if (cast[i] == (unsigned char )c)
			return (&cast[i]);
		i++;
	}
	return (NULL);
}

/*
#include <stdio.h>
int	main(void)
{
	char *s = "babybel the cheese";
	int c = 'c';
	char *str1 = memchr(s, c, 2);
	char *str2 = ft_memchr(s, c, 2);
	printf("%s\n", str1);
	printf("%s\n", str2);
}
*/