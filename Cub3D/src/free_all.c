/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_all.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mapodevi <mapodevi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 21:41:18 by mapodevi          #+#    #+#             */
/*   Updated: 2026/03/10 21:55:47 by mapodevi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	free_map(const char **map, int h)
{
	int	i;

	if (!map)
		return ;
	i = 0;
	while (i < h)
	{
		free((void *)map[i]);
		i++;
	}
	free(map);
}

void	free_all(t_game *game)
{
	if (!game)
		return ;
	if (game->mlx)
	{
		free_sprites(game);
		free_textures(game);
	}
	free_paths(game);
	if (game->map)
	{
		free_map(game->map, game->map_h);
		game->map = NULL;
	}
	if (game->mlx && game->win)
	{
		mlx_destroy_window(game->mlx, game->win);
		game->win = NULL;
	}
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
}
