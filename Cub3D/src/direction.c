/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   direction.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 16:20:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/28 10:21:27 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_line_steps(t_game *game, const t_draw_line *dl, int sx, int sy)
{
	int	x;
	int	y;
	int	dx;
	int	dy;

	x = dl->x0;
	y = dl->y0;
	dx = dl->x1 - dl->x0;
	dy = dl->y1 - dl->y0;
	if (dx < 0)
		dx = -dx;
	if (dy < 0)
		dy = -dy;
	while (x != dl->x1 || y != dl->y1)
	{
		if (x >= 0 && x < game->width && y >= 0 && y < game->height)
			((int *)game->frame.addr)[y * game->width + x] = dl->color;
		if (x != dl->x1)
			x = x + sx;
		if (y != dl->y1)
			y = y + sy;
	}
}

static void	draw_line_pixel(t_game *game, const t_draw_line *dl)
{
	int	sx;
	int	sy;

	sx = 1;
	sy = 1;
	if (dl->x0 > dl->x1)
		sx = -1;
	if (dl->y0 > dl->y1)
		sy = -1;
	draw_line_steps(game, dl, sx, sy);
}

void	draw_direction_arrow(t_game *game)
{
	t_draw_line	dl;

	dl.x0 = 30;
	dl.y0 = 5;
	dl.x1 = 30 + (int)(cos(game->player.angle) * 25);
	dl.y1 = 5 + (int)(sin(game->player.angle) * 25);
	dl.color = 0x0000FF;
	draw_line_pixel(game, &dl);
}

void	draw_player_direction_minimap(t_game *game, int px, int py)
{
	int	i;
	int	x;
	int	y;

	i = 0;
	while (i <= 12)
	{
		x = px + (int)(cos(game->player.angle) * i);
		y = py + (int)(sin(game->player.angle) * i);
		if (x >= game->width - 330 && x < game->width - 10)
			if (y >= 10 && y < 170)
				((int *)game->frame.addr)[y * game->width + x] = 0xFF0000;
		i++;
	}
}
