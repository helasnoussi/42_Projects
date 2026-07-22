/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_load.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 16:20:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/12 11:20:04 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	*sprite_texture(int i)
{
	if (i == 0)
		return ("Textures/character.xpm");
	return ("Textures/flower.xpm");
}

static void	init_sprite(t_game *game, int i, int x, int y)
{
	char	*texture;

	texture = sprite_texture(i);
	game->sprites[i].tex.img = mlx_xpm_file_to_image(game->mlx, texture,
			&game->sprites[i].tex.w, &game->sprites[i].tex.h);
	if (game->sprites[i].tex.img)
	{
		game->sprites[i].tex.addr = mlx_get_data_addr(game->sprites[i].tex.img,
				&game->sprites[i].tex.bpp, &game->sprites[i].tex.line_len,
				&game->sprites[i].tex.endian);
		printf("Sprite %d: loaded %dx%d\n", i, game->sprites[i].tex.w,
			game->sprites[i].tex.h);
	}
	else
		printf("Sprite %d: FAILED to load\n", i);
	game->sprites[i].x = x * TILE_SIZE + (TILE_SIZE / 2);
	game->sprites[i].y = y * TILE_SIZE + (TILE_SIZE / 2);
	game->sprites[i].collected = 0;
	game->sprites[i].move_angle = (double)i * 1.5708;
	game->sprites[i].move_speed = 0.75;
	printf("Sprite %d at (%.0f, %.0f)\n", i, game->sprites[i].x,
		game->sprites[i].y);
}

static void	load_sprites_row(t_game *game, int y)
{
	int	x;

	x = 0;
	while (game->map[y][x] && game->num_sprites < MAX_SPRITES)
	{
		if (game->map[y][x] == '2')
		{
			init_sprite(game, game->num_sprites, x, y);
			((char **)game->map)[y][x] = '0';
			game->num_sprites++;
		}
		x++;
	}
}

void	load_sprites(t_game *game)
{
	int	y;

	game->num_sprites = 0;
	y = 0;
	while (y < game->map_h && game->num_sprites < MAX_SPRITES)
	{
		load_sprites_row(game, y);
		y++;
	}
}
