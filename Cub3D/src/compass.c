/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compass.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 16:20:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/02/28 12:30:18 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_line(t_line *line, const t_line_coords *coords)
{
	int	x0;
	int	x1;
	int	y0;
	int	y1;

	x0 = coords->x0;
	x1 = coords->x1;
	y0 = coords->y0;
	y1 = coords->y1;
	if (x1 > x0)
		line->dx = x1 - x0;
	else
		line->dx = x0 - x1;
	if (y1 > y0)
		line->dy = y1 - y0;
	else
		line->dy = y0 - y1;
	line->sx = 1;
	if (x0 >= x1)
		line->sx = -1;
	line->sy = 1;
	if (y0 >= y1)
		line->sy = -1;
	line->err = line->dx - line->dy;
}

void	draw_line(t_game *game, const t_line_coords *coords)
{
	t_line	line;
	int		x0;
	int		y0;
	int		e2;

	x0 = coords->x0;
	y0 = coords->y0;
	init_line(&line, coords);
	while (1)
	{
		if (x0 >= 0 && x0 < game->width && y0 >= 0 && y0 < game->height)
			((int *)game->frame.addr)[y0 * game->width + x0] = coords->color;
		if (x0 == coords->x1 && y0 == coords->y1)
			break ;
		e2 = 2 * line.err;
		if (e2 > -line.dy)
			line.err = line.err - line.dy;
		if (e2 < line.dx)
			line.err = line.err + line.dx;
		x0 = x0 + line.sx;
		y0 = y0 + line.sy;
	}
}

void	draw_compass(t_game *game, int base_x, int base_y)
{
	t_line_coords	coords;
	int				arrow_len;

	arrow_len = 20;
	coords.x0 = base_x;
	coords.y0 = base_y;
	coords.x1 = base_x + (int)(cos(game->player.angle) * arrow_len);
	coords.y1 = base_y + (int)(sin(game->player.angle) * arrow_len);
	coords.color = 0xFFFFFF;
	draw_line(game, &coords);
}
