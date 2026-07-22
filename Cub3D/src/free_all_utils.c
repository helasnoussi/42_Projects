/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_all_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mapodevi <mapodevi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 21:49:35 by mapodevi          #+#    #+#             */
/*   Updated: 2026/03/16 21:12:24 by mapodevi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	destroy_img(void *mlx, t_img *img)
{
	if (!mlx || !img)
		return ;
	if (img && img->img)
	{
		mlx_destroy_image(mlx, img->img);
		img->img = NULL;
	}
}

void	free_sprites(t_game *game)
{
	int	i;

	i = 0;
	if (!game->mlx)
		return ;
	while (i < game->num_sprites)
	{
		destroy_img(game->mlx, &game->sprites[i].tex);
		i++;
	}
}

void	free_paths(t_game *game)
{
	if (game->path_north)
	{
		free(game->path_north);
		game->path_north = NULL;
	}
	if (game->path_south)
	{
		free(game->path_south);
		game->path_south = NULL;
	}
	if (game->path_east)
	{
		free(game->path_east);
		game->path_east = NULL;
	}
	if (game->path_west)
	{
		free(game->path_west);
		game->path_west = NULL;
	}
}

void	free_textures(t_game *game)
{
	destroy_img(game->mlx, &game->frame);
	destroy_img(game->mlx, &game->tex_north);
	destroy_img(game->mlx, &game->tex_south);
	destroy_img(game->mlx, &game->tex_east);
	destroy_img(game->mlx, &game->tex_west);
	destroy_img(game->mlx, &game->tex_door);
}

int	print_error_return(char *msg)
{
	ft_putstr_fd(msg, 2);
	return (-1);
}
