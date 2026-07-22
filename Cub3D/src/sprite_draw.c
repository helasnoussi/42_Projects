/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_draw.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 16:20:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/28 10:44:17 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	prepare_sprite_draw(t_game *game, t_sprite *spr, t_sprite_draw *dr)
{
	double	sprite_angle;
	double	angle_diff;

	dr->d = (spr->x - game->player.x) * (spr->x - game->player.x);
	dr->d += (spr->y - game->player.y) * (spr->y - game->player.y);
	dr->d = sqrt(dr->d);
	if (dr->d < 2 || dr->d > 500)
		return (0);
	dr->h = (int)(12800.0 / dr->d);
	if (dr->h > 300)
		dr->h = 300;
	dr->sy = game->height / 2 - dr->h / 2;
	sprite_angle = atan2(spr->y - game->player.y, spr->x - game->player.x);
	angle_diff = sprite_angle - game->player.angle;
	while (angle_diff < -M_PI)
		angle_diff += 2.0 * M_PI;
	while (angle_diff > M_PI)
		angle_diff -= 2.0 * M_PI;
	dr->sx = (angle_diff + 0.523599) / 1.047198 * game->width - dr->h / 4;
	return (1);
}

static void	draw_sprite_pixels(t_game *game, t_sprite *spr, t_sprite_draw *dr)
{
	dr->py = 0;
	while (dr->py < dr->h && spr->tex.h > 0)
	{
		dr->px = 0;
		while (dr->px < dr->h / 2 && spr->tex.w > 0)
		{
			if (dr->sy + dr->py >= 0 && dr->sy + dr->py < game->height && dr->sx
				+ dr->px >= 0 && dr->sx + dr->px < game->width)
			{
				dr->tex_x = (dr->px * spr->tex.w) / (dr->h / 2);
				dr->tex_y = (dr->py * spr->tex.h) / dr->h;
				if (dr->tex_x < spr->tex.w && dr->tex_y < spr->tex.h)
				{
					dr->color = get_tex_pixel(&spr->tex, dr->tex_x, dr->tex_y);
					if (dr->color != 0 && (unsigned int)dr->color != 0xFF000000)
						((int *)game->frame.addr)[(dr->sy + dr->py)
							* game->width + (dr->sx + dr->px)] = dr->color;
				}
			}
			dr->px++;
		}
		dr->py++;
	}
}

void	draw_sprites(t_game *game)
{
	t_sprite_draw	dr;
	t_sprite		*spr;
	int				i;

	i = 0;
	while (i < game->num_sprites)
	{
		spr = &game->sprites[i];
		if (!spr->collected && spr->tex.img && prepare_sprite_draw(game, spr,
				&dr))
			draw_sprite_pixels(game, spr, &dr);
		i++;
	}
}
