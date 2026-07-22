/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 12:19:32 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/12 11:37:16 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*ft_strncpy(char *dest, const char *src, char c)
{
	int	i;

	i = 0;
	while (src[i] && src[i] != c)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

static int	get_len(char const *s, char c)
{
	int	i;

	i = 0;
	while (s[i] != c && s[i])
		i++;
	return (i);
}

static void	dump(char **str, int words)
{
	while (words > 0)
	{
		words--;
		free(str[words]);
	}
	free(str);
}

static char	**fill(char const *s, char c, char **split, int count)
{
	int	i;
	int	words;

	i = 0;
	words = 0;
	while (s[i] && words < count)
	{
		if (s[i] && s[i] != c && (i == 0 || s[i - 1] == c))
		{
			split[words] = malloc ((get_len(&s[i], c) + 1) * sizeof(char));
			if (!split[words])
			{
				dump(split, words);
				return (NULL);
			}
			ft_strncpy(split[words], &s[i], c);
			words += 1;
			i++;
		}
		else
			i++;
	}
	return (split);
}

char	**ft_split(char const *s, char c)
{
	char	**split;
	int		i;
	int		count;

	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] != c && (s[i + 1] == '\0' || s[i + 1] == c))
			count += 1;
		i++;
	}
	split = malloc ((count + 1) * sizeof(char *));
	if (!split)
		return (NULL);
	if (!fill(s, c, split, count))
		return (NULL);
	split[count] = NULL;
	return (split);
}

/* #include <stdio.h>
int	main(void)
{
	char **split1 = ft_split("split  ||this|for|me|||||!|", '|');
	char **split2 = ft_split("split  ||this|for|me|||||!|", '|');
	char **split3 = ft_split("      split       this for 
	  me  !       ", ' ');
	char **split4 = ft_split("\0aa\0bbb", '\0');
	char **split5 = ft_split("", '|');

	int	i = 0;
	printf("==============\n");
	while (i < 5)
		printf("%s\n", split1[i++]);
	
	i = 0;
	printf("==============\n");
	while (i < 5)
		printf("%s\n", split2[i++]);

	printf("==============\n");
	i = 0;
	while (i < 5)
		printf("%s\n", split3[i++]);
	
	if (!split4[0])
		printf("0");
	else	printf("%s\n", split4[0]);

	if (!split5[0])
		printf("0");
	else printf("%s\n", split5[0]);

	
	char **split6 = ft_split("hello", ' ');
	if (!split6[0])
		printf("0");
	else printf("%s\n", split6[0]);
} */
