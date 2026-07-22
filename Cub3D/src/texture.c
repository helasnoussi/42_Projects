/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:05:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/02/25 10:25:44 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	load_one_texture(t_game *game, t_img *tex, char *path)
{
	tex->img = mlx_xpm_file_to_image(game->mlx, path, &tex->w, &tex->h);
	if (!tex->img)
		return (1);
	tex->addr = mlx_get_data_addr(tex->img, &tex->bpp, &tex->line_len,
			&tex->endian);
	if (!tex->addr)
		return (1);
	return (0);
}

int	load_textures(t_game *game)
{
	if (load_one_texture(game, &game->tex_north, game->path_north) != 0)
		return (1);
	if (load_one_texture(game, &game->tex_south, game->path_south) != 0)
		return (1);
	if (load_one_texture(game, &game->tex_east, game->path_east) != 0)
		return (1);
	if (load_one_texture(game, &game->tex_west, game->path_west) != 0)
		return (1);
	if (load_one_texture(game, &game->tex_door, "Textures/door.xpm") != 0)
		return (1);
	return (0);
}

t_img	*choose_texture(t_game *game, int side)
{
	if (side == 0)
		return (&game->tex_north);
	else if (side == 1)
		return (&game->tex_south);
	else if (side == 2)
		return (&game->tex_east);
	else
		return (&game->tex_west);
}

int	get_tex_pixel(t_img *tex, int tex_x, int tex_y)
{
	char	*pixel;

	if (!tex || !tex->addr)
		return (0xd9a441);
	if (tex_x < 0 || tex_x >= tex->w || tex_y < 0 || tex_y >= tex->h)
		return (0xd9a441);
	pixel = tex->addr + (tex_y * tex->line_len + tex_x * (tex->bpp / 8));
	return (*(int *)pixel);
}
