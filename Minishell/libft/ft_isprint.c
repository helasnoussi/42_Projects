/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isprint.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 16:07:41 by smarceny          #+#    #+#             */
/*   Updated: 2025/04/25 16:18:48 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

int	ft_isprint(int c)
{
	if (c >= 32 && c < 127)
		return (16384);
	return (0);
}

/*
int	main(void)
{	
	int	= 0;

	i = 0;
	//isprint (verifie le return)
	printf("\n==============================\n");
	i = 95;
	printf("ft_isprint %c : %d | isprint %c : %d", i, ft_isprint(i), i, isprint(i));
}
*/
