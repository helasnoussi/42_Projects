/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_cub_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mapodevi <mapodevi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/11 13:54:29 by mapodevi          #+#    #+#             */
/*   Updated: 2026/03/16 16:49:39 by mapodevi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	ft_atoi(const char *str)
{
	int	res;
	int	sign;

	res = 0;
	sign = 1;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		res = res * 10 + (*str - '0');
		str++;
	}
	return (res * sign);
}

int	skip_spaces(char *s, int i)
{
	while (s[i] && (s[i] == ' ' || s[i] == '\t'))
		i++;
	return (i);
}

void	set_path(char **dest, char *trimmed, int i)
{
	if (*dest)
		free(*dest);
	*dest = ft_strdup(trimmed + skip_spaces(trimmed, i));
}

static int	set_tex_path(char **dest, char *trimmed, int *state, int mask)
{
	if (state[2] & mask)
		return (ft_putstr_fd("Error : duplicated texture definition\n", 2),
			-1);
	state[2] |= mask;
	set_path(dest, trimmed, 2);
	if (!ft_check_ext(*dest, ".xpm"))
		return (ft_putstr_fd("Error : texture extension should be a .xpm\n",
				2), -1);
	return (1);
}

int	parse_texture(t_game *game, char *trimmed, int *state)
{
	if (ft_strncmp(trimmed, "NO", 2) == 0 && (trimmed[2] == ' '
			|| trimmed[2] == '\t'))
		return (set_tex_path(&game->path_north, trimmed, state, 1));
	if (ft_strncmp(trimmed, "SO", 2) == 0 && (trimmed[2] == ' '
			|| trimmed[2] == '\t'))
		return (set_tex_path(&game->path_south, trimmed, state, 2));
	if (ft_strncmp(trimmed, "WE", 2) == 0 && (trimmed[2] == ' '
			|| trimmed[2] == '\t'))
		return (set_tex_path(&game->path_west, trimmed, state, 4));
	if (ft_strncmp(trimmed, "EA", 2) == 0 && (trimmed[2] == ' '
			|| trimmed[2] == '\t'))
		return (set_tex_path(&game->path_east, trimmed, state, 8));
	return (0);
}
