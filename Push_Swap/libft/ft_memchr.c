/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 13:29:48 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/15 19:07:37 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	const unsigned char	*d = (const unsigned char *)s;
	const unsigned char	uc = (unsigned char)c;

	while (n--)
	{
		if (*d == uc)
			return ((void *)d);
		d++;
	}
	return (NULL);
}

/*
int main()
{
       	char str[] = "Hello World";
	int to_find = 'o';
	size_t  len = 13;
	void *result_ft = ft_memchr(str, to_find, len);

	printf( "%s\n", result_ft);	
	return (0);
}

Description: 
The  memchr()  function  scans  the initial n bytes of the memory area pointed
to by s for the first instance of c.  Both c and the bytes of the memory area
pointed to by s are  interpreted as unsigned char.
Rendu: The memchr() and memrchr() functions return a pointer to the matching
byte  or  NULL  if  the
character does not occur in the given memory area.
*/
