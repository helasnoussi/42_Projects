/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 14:02:51 by smarceny          #+#    #+#             */
/*   Updated: 2025/04/28 14:35:46 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		((char *) s)[i] = '\0';
		i++;
	}
}

/*
#include <stdio.h>
int main(void)
{
	int	i;
	int	value = 97;
	int	tab1[5];
	char tab2[5];

    i = 0;
	while (i < 5)
		tab1[i++] = value;
	i = 0;
	while (i < 5)
		tab2[i++] = value;

	//BEFORE
	i = 0;
	while (i < 5)
		printf("%d ", tab1[i++]);
	printf("\n");
	i = 0;
	while (i < 5)
		printf("%c ", tab2[i++]);
	printf("\n");

	bzero(tab1, 5);
	bzero(tab2, 5);
	printf("\n");
	
	//AFTER 
	i = 0;
	while (i < 5)
		printf("%d ", tab1[i++]);
	printf("\n");

	i = 0;
	while (i < 5)
		printf("%d ", tab2[i++]);
	printf("\n");

	printf("\n======================\n");

	value = 98;
	i = 0;
	while (i < 5)
		tab1[i++] = value;
	i = 0;
	while (i < 5)
		tab2[i++] = value;

	//BEFORE
	i = 0;
	while (i < 5)
		printf("%d ", tab1[i++]);
	printf("\n");
	i = 0;
	while (i < 5)
		printf("%c ", tab2[i++]);
	printf("\n");

	bzero(tab1, 5);
	bzero(tab2, 5);
	printf("\n");
	
	//AFTER 
	i = 0;
	while (i < 5)
		printf("%d ", tab1[i++]);
	printf("\n");

	i = 0;
	while (i < 5)
		printf("%d ", tab2[i++]);
	printf("\n");
}
*/