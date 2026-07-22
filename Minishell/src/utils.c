/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:52:03 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:11:59 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "libft.h"
#include "minishell.h"

void	clean_exit(t_data *cache, int status)
{
	free_cache(cache, 1);
	exit(status);
}

char	**lcpy_2d_arr(const char **arr, int len)
{
	char	**res;
	int		i;

	if (!arr)
		return (NULL);
	res = malloc(sizeof(char *) * (len + 1));
	if (!res)
		return (NULL);
	i = 0;
	while (arr && arr[i] && i < len)
	{
		res[i] = ft_strdup(arr[i]);
		if (!res[i])
			return (dump(res, i), NULL);
		i++;
	}
	res[i] = NULL;
	return (res);
}

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	if (ft_strlen(s1) != ft_strlen(s2))
		return (0);
	while (s1 && s1[i] && s2 && s2[i])
	{
		if (s1[i] != s2[i])
			return (0);
		i++;
	}
	return (1);
}

int	hook_event(void)
{
	return (0);
}

char	*ft_strjoin_free(char *s1, char *s2)
{
	char	*res;
	int		i;
	int		p;

	res = malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!res)
		return (NULL);
	i = 0;
	p = 0;
	while (s1 && s1[p])
		res[i++] = s1[p++];
	p = 0;
	while (s2 && s2[p])
		res[i++] = s2[p++];
	res[i] = '\0';
	if (s1)
		free(s1);
	return (res);
}
