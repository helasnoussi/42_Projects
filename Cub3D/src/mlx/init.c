/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mapodevi <mapodevi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:05:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/26 11:32:06 by mapodevi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	init_game(t_game *game, const char *cub_file)
{
	ft_bzero(game, sizeof(*game));
	game->width = WIN_WIDTH;
	game->height = WIN_HEIGHT;
	if (init_mlx(game) != 0)
	{
		free_all(game);
		return (1);
	}
	if (init_frame(game) != 0)
	{
		free_all(game);
		return (1);
	}
	if (init_assets(game, cub_file) != 0)
	{
		free_all(game);
		return (1);
	}
	return (0);
}

int	game_run(char **argv)
{
	t_game		game;
	const char	*cub_file;

	cub_file = argv[1];
	if (init_game(&game, cub_file) != 0)
	{
		free_all(&game);
		exit(1);
	}
	render_frame(&game);
	mlx_hook(game.win, 17, 0, (int (*)(void))on_destroy, &game);
	mlx_hook(game.win, 2, 1L << 0, (int (*)(void))key_press, &game);
	mlx_hook(game.win, 3, 1L << 1, (int (*)(void))key_release, &game);
	mlx_hook(game.win, 6, 1L << 6, (int (*)(void))mouse_hook, &game);
	mlx_loop_hook(game.mlx, (int (*)(void))loop_hook, &game);
	mlx_loop(game.mlx);
	return (0);
}
