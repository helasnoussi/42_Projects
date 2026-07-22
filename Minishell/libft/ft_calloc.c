/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 11:03:51 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/12 15:51:42 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	size_t	i;
	void	*calloc;

	i = 0;
	if (nmemb == 0 || size == 0)
	{
		calloc = malloc(0);
		if (!calloc)
			return (NULL);
		return (calloc);
	}
	calloc = malloc (nmemb * size);
	if (!calloc)
		return (NULL);
	while (i < nmemb * size)
	{
		((unsigned char *)calloc)[i] = 0;
		i++;
	}
	return (calloc);
}

/*
#include <stdio.h>
int main(void)
{
    char c = 'c';
    char *s1 = ft_calloc(0, c);
	char *s2 = calloc(0, c);
    //int i;

	printf("%zu\n", (long)&s1);
	printf("%zu\n", (long)&s2);
}
*/
