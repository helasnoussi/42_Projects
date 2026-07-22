/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 10:00:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/02/25 13:13:26 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	load_doors(t_game *game)
{
	int	y;

	game->num_doors = 0;
	y = 0;
	while (y < game->map_h && game->num_doors < 20)
	{
		scan_doors_row(game, y);
		y++;
	}
}

void	update_doors(t_game *game)
{
	int	i;

	i = 0;
	while (i < game->num_doors)
	{
		update_door_state(game, i);
		i++;
	}
}

int	is_door_at(t_game *game, double x, double y)
{
	int		i;
	double	dx;
	double	dy;
	double	dist;

	i = 0;
	while (i < game->num_doors)
	{
		if (!game->doors[i].open)
		{
			dx = game->doors[i].x - x;
			dy = game->doors[i].y - y;
			dist = sqrt(dx * dx + dy * dy);
			if (dist < PLAYER_RADIUS + 20)
				return (1);
		}
		i++;
	}
	return (0);
}
