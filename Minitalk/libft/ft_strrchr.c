/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 14:39:57 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/15 18:15:19 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// function is like strchr() except that if c is not found in s, then it returns
// a pointer to the null byte at the end of s, rather than NULL.
#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	int	i;

	i = ft_strlen(s);
	while (i >= 0)
	{
		if (s[i] == (char)c)
			return ((char *)s + i);
		i--;
	}
	return (NULL);
}
/*
int	main(void)
{
	const char	*str = "quelle belle journee";
	char		*result;

	result = ft_strrchr(str, 'l');
	if (result)
		printf("dernier 'l' trouvea : \"%s\"\n", result);
	else
		printf("'l' non trouve\n");
	return (0);
}
*/
