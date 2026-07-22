/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_minimap.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 16:20:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/12 13:59:32 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_square(t_minimap *m, int px, int py, const t_square *sq)
{
	int	sx;
	int	sy;

	sx = 0;
	while (sx < sq->size && px + sx < m->game->width)
	{
		sy = 0;
		while (sy < sq->size && py + sy < m->game->height)
		{
			if (px + sx >= m->x && px + sx < m->x + m->w && py + sy >= m->y
				&& py + sy < m->y + m->h)
				((int *)m->game->frame.addr)[(py + sy) * m->game->width + (px
						+ sx)] = sq->color;
			sy++;
		}
		sx++;
	}
}

static void	draw_map_tiles_only(t_minimap *m)
{
	int			x;
	int			y;
	t_square	sq;

	sq.size = m->scale;
	sq.color = 0x444444;
	y = 0;
	while (y < m->game->map_h)
	{
		x = 0;
		while (x < (int)ft_strlen(m->game->map[y]))
		{
			if (m->game->map[y][x] == '1')
				draw_square(m, m->x + x * m->scale, m->y + y * m->scale, &sq);
			x++;
		}
		y++;
	}
}

static void	draw_sprites_on_map(t_game *game, t_minimap *m, t_square *sq)
{
	int	i;
	int	sx;
	int	sy;

	sq->size = 4;
	sq->color = 0xFF69B4;
	i = 0;
	while (i < game->num_sprites)
	{
		if (!game->sprites[i].collected)
		{
			sx = m->x + (int)(game->sprites[i].x * m->scale / TILE_SIZE) - 2;
			sy = m->y + (int)(game->sprites[i].y * m->scale / TILE_SIZE) - 2;
			draw_square(m, sx, sy, sq);
		}
		i++;
	}
}

static void	draw_doors_on_map(t_game *game, t_minimap *m, t_square *sq)
{
	int	i;
	int	sx;
	int	sy;

	sq->size = 5;
	i = -1;
	while (++i < game->num_doors)
	{
		sx = m->x + (int)(game->doors[i].x * m->scale / TILE_SIZE) - 2;
		sy = m->y + (int)(game->doors[i].y * m->scale / TILE_SIZE) - 2;
		if (game->doors[i].open)
			sq->color = 0xFF0000;
		else
			sq->color = 0x0000FF;
		draw_square(m, sx, sy, sq);
	}
}

void	draw_minimap(t_game *game)
{
	t_minimap	m;
	t_square	sq;
	int			x;
	int			y;

	m = (t_minimap){game, 320, 160, game->width - 330, 10, 8};
	sq = (t_square){0, 0};
	draw_map_tiles_only(&m);
	draw_sprites_on_map(game, &m, &sq);
	draw_doors_on_map(game, &m, &sq);
	x = m.x + (int)(game->player.x * m.scale / TILE_SIZE) - 3;
	y = m.y + (int)(game->player.y * m.scale / TILE_SIZE) - 3;
	sq = (t_square){6, 0xFF0000};
	draw_square(&m, x, y, &sq);
	draw_player_direction_minimap(game, x + 3, y + 3);
}
