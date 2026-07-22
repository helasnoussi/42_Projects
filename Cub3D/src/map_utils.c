/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 15:55:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/13 12:23:02 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char	*ft_strchr(const char *s, int c)
{
	int	i;

	i = 0;
	while (s[i] && s[i] != (char)c)
		i++;
	if (s[i] == (char)c)
		return ((char *)&s[i]);
	return (NULL);
}

static int	set_player_spawn(t_game *game, int x, int y, int *spawn_count)
{
	char	spawn_dir;

	spawn_dir = game->map[y][x];
	(*spawn_count)++;
	if (*spawn_count > 1)
		return (2);
	if (spawn_dir == 'N')
		game->player.angle = 3 * M_PI_2;
	else if (spawn_dir == 'S')
		game->player.angle = M_PI_2;
	else if (spawn_dir == 'E')
		game->player.angle = 0;
	else
		game->player.angle = M_PI;
	game->player.x = x * TILE_SIZE + (TILE_SIZE * 0.5);
	game->player.y = y * TILE_SIZE + (TILE_SIZE * 0.5);
	((char **)game->map)[y][x] = '0';
	return (0);
}

int	place_player_on_open(t_game *game)
{
	int	y;
	int	x;
	int	spawn_count;
	int	status;

	y = 0;
	spawn_count = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (ft_strchr("NSEW", game->map[y][x]))
			{
				status = set_player_spawn(game, x, y, &spawn_count);
				if (status != 0)
					return (status);
			}
			x++;
		}
		y++;
	}
	if (spawn_count == 1)
		return (0);
	return (1);
}

int	is_wall_cell(t_game *game, int x, int y)
{
	if (y < 0 || y >= game->map_h)
		return (1);
	if (x < 0 || x >= (int)ft_strlen(game->map[y]))
		return (1);
	if (game->map[y][x] == 'D')
		return (0);
	return (game->map[y][x] == '1');
}

int	is_wall_at(t_game *game, double x, double y)
{
	int	cell_x;
	int	cell_y;

	cell_x = (int)(x / TILE_SIZE);
	cell_y = (int)(y / TILE_SIZE);
	return (is_wall_cell(game, cell_x, cell_y));
}
