/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 12:36:40 by helsnous          #+#    #+#             */
/*   Updated: 2025/06/28 16:14:07 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_words(const char *s, char c)
{
	int	count;
	int	in_word;

	count = 0;
	in_word = 0;
	while (*s)
	{
		if (*s != c && !in_word)
		{
			in_word = 1;
			count++;
		}
		else if (*s == c)
			in_word = 0;
		s++;
	}
	return (count);
}

static char	*word_dup(const char *start, int len)
{
	char	*word;
	int		i;

	word = malloc(sizeof(char) * (len + 1));
	i = 0;
	if (!word)
		return (NULL);
	while (i < len)
	{
		word[i] = start[i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

char	**split(char *s, char c)
{
	int				i;
	t_stack_node	min;

	i = 0;
	min.start = 0;
	min.count = count_words(s, c);
	min.arr = malloc(sizeof(char *) * (min.count + 1));
	if (!min.arr)
		return (NULL);
	while (*s)
	{
		while (*s == c && *s)
			s++;
		min.start = 0;
		while (s[min.start] && s[min.start] != c)
			min.start++;
		if (min.start > 0)
		{
			min.arr[i++] = word_dup(s, min.start);
			if (!min.arr[i - 1])
				return (free_split(min.arr), NULL);
		}
		s += min.start;
	}
	return (min.arr[i] = NULL, min.arr);
}
