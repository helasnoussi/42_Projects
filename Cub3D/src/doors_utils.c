/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 16:50:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/28 10:45:21 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_door(t_game *game, int x, int y)
{
	int	i;

	i = game->num_doors;
	game->doors[i].x = x * TILE_SIZE + (TILE_SIZE * 0.5);
	game->doors[i].y = y * TILE_SIZE + (TILE_SIZE * 0.5);
	game->doors[i].open = 0;
	game->doors[i].open_time = 0;
	game->doors[i].close_time = 0;
	printf("Door %d loaded at (%.0f, %.0f)\n", i, game->doors[i].x,
		game->doors[i].y);
	game->num_doors++;
}

void	scan_doors_row(t_game *game, int y)
{
	int	x;

	x = 0;
	while (x < (int)ft_strlen(game->map[y]) && game->num_doors < 20)
	{
		if (game->map[y][x] == 'D')
			init_door(game, x, y);
		x++;
	}
}

void	update_door_state(t_game *game, int i)
{
	double	dx;
	double	dy;
	double	dist;

	dx = game->doors[i].x - game->player.x;
	dy = game->doors[i].y - game->player.y;
	dist = sqrt(dx * dx + dy * dy);
	if (dist < 150)
	{
		game->doors[i].open = 1;
		game->doors[i].open_time = 0;
	}
	if (game->doors[i].open)
	{
		game->doors[i].open_time += 0.016;
		if (game->doors[i].open_time > 3.0)
		{
			game->doors[i].open = 0;
			game->doors[i].open_time = 0;
		}
	}
}
