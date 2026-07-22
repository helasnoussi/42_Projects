/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isdigit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 14:43:29 by smarceny          #+#    #+#             */
/*   Updated: 2025/04/25 15:23:25 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (2048);
	return (0);
}

/*
int main(void)
{
	int	i;

	i = 0;
	//isdigit
	printf("==============================");
	printf("\n");
	printf("ft_isdigit\n");
	i = 48;
	while (i++ < 123)		
		printf("%c : %d | ", i, ft_isdigit(i));
	printf("\n");
	printf("==============================");
	printf("\n");
	printf("isdigit\n");
	i = 48;
	while (i++ < 123)		
		printf("%c : %d | ", i, isdigit(i));
	printf("\n");
}
*/ 