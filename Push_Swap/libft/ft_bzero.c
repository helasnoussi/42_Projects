/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:01:48 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/15 18:37:14 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	ft_memset(s, 0, n);
}

/*
 Description:The  bzero()  function  erases  the data in the n bytes of
 the memory starting at the location pointed to by s,
 by writing zeros (bytes containing '\0') to that area.
#include <stdio.h>
#include <string.h>

int	main(void)
{
	int		v[20];

	for (int i = 0; i < 20; ++i)
		v[i] = 42;

	for (int i = 0; i < 20; ++i)
		printf("%d\n", v[i]);
	puts("");

	ft_bzero(v, 9);

	for (int i = 0; i < 20; ++i)
		printf("%d\n", v[i]);

}
*/
