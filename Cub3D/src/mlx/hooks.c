/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:05:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/12 13:55:00 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	key_press(int code, void *param)
{
	t_game	*game;

	game = (t_game *)param;
	if (code == KE_W)
		game->key_w = 1;
	else if (code == KE_A)
		game->key_a = 1;
	else if (code == KE_S)
		game->key_s = 1;
	else if (code == KE_D)
		game->key_d = 1;
	else if (code == KE_LEFT)
		game->key_l = 1;
	else if (code == KE_RIGHT)
		game->key_r = 1;
	else if (code == KE_UP)
		game->key_up = 1;
	else if (code == KE_DOWN)
		game->key_down = 1;
	else if (code == KE_ESC || code == 53)
	{
		free_all(game);
		exit(0);
	}
	return (0);
}

int	key_release(int code, void *param)
{
	t_game	*game;

	game = (t_game *)param;
	if (code == KE_W)
		game->key_w = 0;
	else if (code == KE_A)
		game->key_a = 0;
	else if (code == KE_S)
		game->key_s = 0;
	else if (code == KE_D)
		game->key_d = 0;
	else if (code == KE_LEFT)
		game->key_l = 0;
	else if (code == KE_RIGHT)
		game->key_r = 0;
	else if (code == KE_UP)
		game->key_up = 0;
	else if (code == KE_DOWN)
		game->key_down = 0;
	return (0);
}

int	on_destroy(t_game *game)
{
	free_all(game);
	exit(0);
	return (0);
}

int	mouse_hook(int x, int y, void *param)
{
	t_game	*game;
	int		delta_x;

	(void)y;
	game = (t_game *)param;
	if (!game->mouse_init)
	{
		game->mouse_last_x = x;
		game->mouse_init = 1;
		return (0);
	}
	delta_x = x - game->mouse_last_x;
	game->player.angle += delta_x * 0.02;
	game->player.angle = normalize_angle(game->player.angle);
	game->mouse_last_x = x;
	return (0);
}

int	loop_hook(void *param)
{
	t_game	*game;
	double	dx;
	double	dy;

	game = (t_game *)param;
	dx = 0;
	dy = 0;
	handle_move(game, &dx, &dy);
	gamely_turn(game);
	try_move_player(game, dx, dy);
	update_sprites(game);
	update_doors(game);
	check_sprite_collision_collect(game);
	render_frame(game);
	if (game->game_finished)
	{
		mlx_set_font(game->mlx, game->win, "9x15bold");
		mlx_string_put(game->mlx, game->win, game->width / 2 - 35, game->height
			/ 2, 0x0000FF, "THE END");
	}
	return (0);
}
