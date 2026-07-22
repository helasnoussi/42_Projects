/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 16:33:50 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/29 12:29:10 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*dup;
	size_t	total;
	size_t	i;

	i = 0;
	total = ft_strlen(s);
	if (start >= total)
		return (ft_strdup(""));
	total -= start;
	if (total > len)
		total = len;
	dup = malloc((total + 1) * sizeof(char));
	if (!dup)
		return (NULL);
	while (s[start + i] && i < total)
	{
		dup[i] = (char)s[start + i];
		i++;
	}
	dup[i] = '\0';
	return ((char *)dup);
}

/* #include <stdio.h>
int	main(void)
{
	char *str = "Edgeworth";
	unsigned int start = 2;
	size_t	len = 6;
	char *result = ft_substr(str, start, len);

	if (!result)
		printf("0");
	else printf("%s\n", result);
} */
