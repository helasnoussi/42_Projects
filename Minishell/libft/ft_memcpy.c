/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 14:41:14 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/01 14:32:31 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t	i;

	if (!dest && !src)
		return (NULL);
	i = 0;
	while (i < n)
	{
		((char *)dest)[i] = ((const char *)src)[i];
		i++;
	}
	return (dest);
}

/*
#include <stdio.h>
int	main(void)
{
	char *src = " ";
	//char *dest1;
	char	idest1[10];
	char	idest2[10];
	//int	i;

	//REAL FUNC
	memcpy(idest1, src, 7);
	printf("%s\n", idest1);

	printf("=================\n");
	//MY FUNC
	ft_memcpy(idest2, src, 7);
	printf("%s\n", idest2);
}
*/
