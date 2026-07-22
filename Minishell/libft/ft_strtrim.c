/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 14:57:44 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/12 11:38:28 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	is_set(char const *set, char c)
{
	int	i;

	i = 0;
	while (set[i])
	{
		if (set[i] == c)
			return (1);
		i++;
	}
	return (0);
}

static char	*fill(char const *s1, char *trim, int max)
{
	int	index;

	index = 0;
	while (s1[index] && index < max)
	{
		trim[index] = s1[index];
		index++;
	}
	trim[index] = '\0';
	return (trim);
}

static int	set_first(char const *s1, char const *set)
{
	int	i;

	i = 0;
	while (is_set(set, s1[i]) == 1)
		i++;
	return (i);
}

static int	set_last(char const *s1, char const *set)
{
	int	i;
	int	last;

	last = ft_strlen(s1);
	i = 0;
	while (is_set(set, s1[last - i - 1]) == 1)
		i++;
	last = last - i;
	return (last);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	int		first;
	int		last;
	int		s_len;
	char	*trim;

	s_len = ft_strlen(s1);
	first = set_first(s1, set);
	last = set_last(s1, set);
	if (last == 0 && first == s_len)
	{
		trim = malloc(1);
		if (!trim)
			return (NULL);
		trim[0] = '\0';
		return (trim);
	}
	trim = malloc((last - first + 1) * sizeof(char));
	if (!trim)
		return (NULL);
	fill(&s1[first], trim, last - first);
	return (trim);
}

/* #include <stdio.h>
int	main(void)
{
	char *str = "";
	char *set = " \n\t";
	char *result = ft_strtrim(str, set);

	if (!result)
		printf("0");
	else printf("%s\n", result);

	int i = 0;
	while (result[i])
		i++;
	printf("%d\n", i);
} */
