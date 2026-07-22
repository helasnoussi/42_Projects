/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isascii.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 15:41:53 by smarceny          #+#    #+#             */
/*   Updated: 2025/04/25 15:59:40 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isascii(int c)
{
	if (c >= 0 && c <= 127)
		return (1);
	return (0);
}

/*
int	main(void)
{
	int	i;

	i = 0;
	//isascii
	printf("==============================");
	printf("\n");
	printf("ft_isascii\n");
	i = 48;
	while (i++ < 123)		
		printf("%c : %d | ", i, ft_isascii(i));
	printf("\n");
	printf("==============================");
	printf("\n");
	printf("isascii\n");
	i = 48;
	while (i++ < 123)		
		printf("%c : %d | ", i, isascii(i));
	printf("\n");
}
*/