/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 13:40:55 by smarceny          #+#    #+#             */
/*   Updated: 2025/04/29 15:18:18 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *s, int c, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		((char *)s)[i] = c;
		i++;
	}
	return (s);
}

/*
#include <stdio.h>
int main(void)
{
    int tab1[5];
    char tab2[5];
    int i;

    int integer = 42;
    i = 0;
    memset(tab1, integer, 5);
    memset(tab2, integer, 5);

    while (i < 5)
        printf("%d ", tab1[i++]);
    printf("\n");
    
    i = 0;
    while (i < 5)
        printf("%c ", tab2[i++]);

    printf("\n====================\n");

    integer = 98;
    i = 0;
    ft_memset(tab1, integer, 5);
    ft_memset(tab2, integer, 5);

    while (i < 5)
        printf("%d ", tab1[i++]);
    printf("\n");
    
    i = 0;
    while (i < 5)
        printf("%c ", tab2[i++]);
    printf("\n");
}
*/