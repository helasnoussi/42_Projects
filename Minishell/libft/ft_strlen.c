/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 13:30:12 by smarceny          #+#    #+#             */
/*   Updated: 2025/04/25 13:55:01 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}
/* 
int	main(void)
{
	char	*nomodif = "charlie";

	//strlen
	printf("\n==============================\n");
	printf("ft_strlen: %zu\n", ft_strlen(nomodif));
	printf("strlen: %lu", strlen(nomodif));
	printf("\n==============================\n");
}
*/