/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@ student.42.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 08:05:45 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/17 11:16:05 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	unsigned int	i;
	char			*result;

	if (!s)
		if (!f)
			return (NULL);
	i = 0;
	result = (char *)malloc(sizeof(char) * (ft_strlen(s)) + 1);
	if (!result)
		return (NULL);
	while (s[i] != '\0')
	{
		result[i] = f(i, s[i]);
		i++;
	}
	result[i] = '\0';
	return (result);
}

/*
char	map_fonction(unsigned int i, char c)
{
        if (i% 2 == 0 && c >= 'a' && c <= 'z')
                return (c - 32);
        return (c);
}

int	main(void)
{
 	char *str = "bonjour.";
	char *result;
	result = ft_strmapi(str, map_fonction);
	if (result)
	{
		
 		printf("original: %s\n", str);
 		printf("transformed :%s\n", result);
		free (result);
	}
	else
	{
		printf("erreur d'allocationou NULL.\n");
	}
	return 0;
}
*/
