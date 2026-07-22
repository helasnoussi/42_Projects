/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 15:01:42 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/15 19:14:36 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*ptr;
	size_t	total;

	total = nmemb * size;
	if (nmemb != 0 && total / nmemb != size)
		return (NULL);
	ptr = malloc(total);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, total);
	return (ptr);
}

/*
int main (void)
{
	size_t	count;
	size_t	size;
	int		*arr;
	size_t	i;

	count = 5;
	size = sizeof(int);
	arr = (int *)ft_calloc(count,size);
	if (!arr)
	{
		printf("allocation echouee ,\n");
		return (1);
	}
	i = 0;
	while (i < count)
	{
		i++;
		printf("arr[%zu] = %d\n", i, arr[i]);
	}
	free(arr);
	return (0);
}

function allocates memory for an array of nmemb elements of size
 bytes each and returns  a pointer to the allocated memory.
 The memory is set to zero.
If nmemb or size is 0, then calloc() returns either NULL or a unique
pointer value that can later  be  successfully  passed  to	free(void).
If the multiplication of nmemb and size would result in integer
overflow, then calloc() returns an error.
By contrast, an integer overflow would
not be detected in the following call to	malloc(void), with the result
that an incorrectly sized block of memory would be allocated.
(void*) pointeur vers la memoire allouee*/
