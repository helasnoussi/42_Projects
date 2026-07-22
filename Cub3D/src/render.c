/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 14:50:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/02/27 08:19:49 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	cast_ray(t_game *game, double angle, t_ray *r)
{
	init_ray(r, game, angle);
	init_step(r);
	dda_loop(game, r);
	calc_hit_info(r, angle, game->player.angle);
}

static void	draw_wall_pixel(t_game *game, int x, int y, t_ray *r)
{
	t_img		*tex;
	int			wall_h;
	int			color;
	t_tex_calc	calc;

	wall_h = (int)(12800.0 / r->dist);
	if (wall_h > 10000)
		wall_h = 10000;
	tex = select_wall_texture(game, r);
	calc.wall_h = wall_h;
	calc.y = y;
	calc_tex_xy(game, r, tex, &calc);
	color = get_tex_pixel(tex, calc.tex_x, calc.tex_y);
	((int *)game->frame.addr)[y * game->width + x] = color;
}

static void	draw_wall(t_game *game, int x, t_ray *r)
{
	int	y;
	int	wall_h;

	wall_h = (int)(12800.0 / r->dist);
	if (wall_h > 10000)
		wall_h = 10000;
	y = 0;
	while (y < game->height)
	{
		if (y >= (game->height - wall_h) / 2 && y < (game->height + wall_h) / 2)
			draw_wall_pixel(game, x, y, r);
		else if (y < game->height / 2)
			((int *)game->frame.addr)[y * game->width
				+ x] = game->ceiling_color;
		else
			((int *)game->frame.addr)[y * game->width + x] = game->floor_color;
		y++;
	}
}

void	render_frame(t_game *game)
{
	int		x;
	double	angle;
	t_ray	r;

	x = 0;
	while (x < game->width)
	{
		angle = game->player.angle - 0.523599 + (double)x / game->width
			* 1.047198;
		cast_ray(game, angle, &r);
		draw_wall(game, x, &r);
		x++;
	}
	draw_sprites(game);
	mlx_put_image_to_window(game->mlx, game->win, game->frame.img, 0, 0);
	draw_minimap(game);
}
