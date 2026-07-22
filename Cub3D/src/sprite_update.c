/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_update.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 16:20:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/02/26 09:34:33 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	sprite_blocked(t_game *game, double nx, double ny)
{
	if (is_wall_at(game, nx - SPRITE_RADIUS, ny - SPRITE_RADIUS)
		|| is_wall_at(game, nx + SPRITE_RADIUS, ny - SPRITE_RADIUS)
		|| is_wall_at(game, nx - SPRITE_RADIUS, ny + SPRITE_RADIUS)
		|| is_wall_at(game, nx + SPRITE_RADIUS, ny + SPRITE_RADIUS))
		return (1);
	return (0);
}

static void	move_sprite(t_game *game, t_sprite *spr)
{
	double	nx;
	double	ny;
	double	speed;

	speed = spr->move_speed;
	nx = spr->x + cos(spr->move_angle) * speed;
	ny = spr->y + sin(spr->move_angle) * speed;
	if (sprite_blocked(game, nx, ny))
		spr->move_angle += 3.14159265;
	else
	{
		spr->x = nx;
		spr->y = ny;
	}
}

void	update_sprites(t_game *game)
{
	int			i;
	t_sprite	*spr;

	i = 0;
	while (i < game->num_sprites)
	{
		spr = &game->sprites[i];
		if (!spr->collected)
			move_sprite(game, spr);
		i++;
	}
}
