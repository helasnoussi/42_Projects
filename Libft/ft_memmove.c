/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 09:23:22 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/15 19:01:24 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
DESCRIPTION
 The  memmove()  function  copies n bytes from memory area src to memory area
 dest. The memory areas may overlap: copying takes place as though the bytes
 in src are first copied into a tem‐porary  array that does not overlap src
 or dest, and the bytes are then copied
 from the tempo‐
 rary array to dest.
RETURN VALUE
The	memmove(void) function returns a pointer to dest.
*/
#include "libft.h"

void	*ft_memmove(void *dst, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s = (const unsigned char *)src;

	d = (unsigned char *)dst;
	if (d == s || n == 0)
		return (dst);
	if (d < s)
	{
		while (n--)
			*d++ = *s++;
	}
	else
	{
		d += n;
		s += n;
		while (n--)
			*--d = *--s;
	}
	return (dst);
}

/*
#include <stdio.h>
#include <stdlib.h>

int main  (void)
{
char	src[] = "coucou";
char	dest[] = "salut les amis";

ft_memmove(dest, src, 6);
puts(dest);
}
*/
