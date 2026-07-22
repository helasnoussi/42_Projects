/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_move.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+ +:++:+     */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 17:10:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/02/25 17:10:00 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	gamely_turn(t_game *game)
{
	if (game->key_l)
		game->player.angle -= 0.03;
	if (game->key_r)
		game->player.angle += 0.03;
	game->player.angle = normalize_angle(game->player.angle);
}

void	try_move_player(t_game *game, double dx, double dy)
{
	double	new_x;
	double	new_y;

	new_x = game->player.x + dx;
	new_y = game->player.y + dy;
	if (!is_blocked(game, new_x, new_y) && !check_sprite_collision(game, new_x,
			new_y))
	{
		game->player.x = new_x;
		game->player.y = new_y;
		return ;
	}
	if (!is_blocked(game, new_x, game->player.y)
		&& !check_sprite_collision(game, new_x, game->player.y))
		game->player.x = new_x;
	if (!is_blocked(game, game->player.x, new_y)
		&& !check_sprite_collision(game, game->player.x, new_y))
		game->player.y = new_y;
}
