/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 12:53:35 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/15 18:47:07 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

void	*ft_memset(void *s, int c, size_t n)
{
	unsigned char	*p;

	p = (unsigned char *)s;
	while (n--)
		*p++ = (unsigned char)c;
	return (s);
}
/*
 La fonction memset() remplit les n premiers octets de la zone
 mémoire pointée par b avec l'octet c.
 Valeur renvoyee : La fonction memset() renvoie un pointeur sur la zone
 mémoire b.

#include <stdio.h>

int main(void)
{
	printf("Hello World!\n");
	return (0);
}
*/
