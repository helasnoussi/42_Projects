/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 15:00:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/14 09:55:57 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double	normalize_angle(double angle)
{
	angle = fmod(angle, 6.283185307179586);
	if (angle < 0)
		angle += 6.283185307179586;
	return (angle);
}

void	handle_move(t_game *game, double *dx, double *dy)
{
	if (game->key_w || game->key_up)
	{
		*dx += cos(game->player.angle) * 0.5;
		*dy += sin(game->player.angle) * 0.5;
	}
	if (game->key_s || game->key_down)
	{
		*dx -= cos(game->player.angle) * 0.5;
		*dy -= sin(game->player.angle) * 0.5;
	}
	if (game->key_a)
	{
		*dx += sin(game->player.angle) * 0.5;
		*dy -= cos(game->player.angle) * 0.5;
	}
	if (game->key_d)
	{
		*dx -= sin(game->player.angle) * 0.5;
		*dy += cos(game->player.angle) * 0.5;
	}
}

int	is_blocked(t_game *game, double x, double y)
{
	double	r;

	r = PLAYER_RADIUS;
	if (is_wall_at(game, x - r, y - r))
		return (1);
	if (is_wall_at(game, x + r, y - r))
		return (1);
	if (is_wall_at(game, x - r, y + r))
		return (1);
	if (is_wall_at(game, x + r, y + r))
		return (1);
	if (is_door_at(game, x, y))
		return (1);
	return (0);
}

int	check_sprite_collision(t_game *game, double x, double y)
{
	double	dx;
	double	dy;
	double	dist;
	int		i;

	i = 0;
	while (i < game->num_sprites)
	{
		if (!game->sprites[i].collected)
		{
			dx = game->sprites[i].x - x;
			dy = game->sprites[i].y - y;
			dist = sqrt(dx * dx + dy * dy);
			if (dist < (PLAYER_RADIUS + SPRITE_RADIUS))
				return (1);
		}
		i++;
	}
	return (0);
}
