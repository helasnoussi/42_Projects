/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalnum.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 15:24:59 by smarceny          #+#    #+#             */
/*   Updated: 2025/04/25 15:33:42 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isalnum(int c)
{
	if (ft_isalpha(c) || ft_isdigit(c))
		return (8);
	return (0);
}

/*
int	main(void)
{
	int	i;

	i = 0;
	//isalnum
	printf("==============================");
	printf("\n");
	printf("ft_isalnum\n");
	i = 48;
	while (i++ < 123)		
		printf("%c : %d | ", i, ft_isalnum(i));
	printf("\n");
	printf("==============================");
	printf("\n");
	printf("isalnum\n");
	i = 48;
	while (i++ < 123)		
		printf("%c : %d | ", i, isalnum(i));
	printf("\n");
}
*/