/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalpha.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 14:00:45 by smarceny          #+#    #+#             */
/*   Updated: 2025/04/25 15:14:10 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

int	ft_isalpha(int c)
{
	if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z' ))
		return (1024);
	return (0);
}
/*
int	main(void)
{
	int	i;

	i = 0;
	//isalpha
	i = 48;
	printf("ft_isalpha\n");
	while (i++ < 123)		
		printf("%c : %d | ", i, ft_isalpha(i));
	printf("\n");
	printf("==============================");
	printf("\n");
	i = 48;
	printf("isalpha\n");
	while (i++ < 123)		
		printf("%c : %d | ", i, isalpha(i));
	printf("\n");
}
*/