/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_collect.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mapodevi <mapodevi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 16:20:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/09 17:27:26 by mapodevi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	count_collected(t_game *game)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (i < game->num_sprites)
	{
		if (game->sprites[i].collected)
			count++;
		i++;
	}
	return (count);
}

static void	mark_game_finished(t_game *game)
{
	if (count_collected(game) == game->num_sprites)
		game->game_finished = 1;
}

void	check_sprite_collision_collect(t_game *game)
{
	double	dx;
	double	dy;
	double	dist;
	int		i;

	i = 0;
	while (i < game->num_sprites)
	{
		if (!game->sprites[i].collected)
		{
			dx = game->sprites[i].x - game->player.x;
			dy = game->sprites[i].y - game->player.y;
			dist = sqrt(dx * dx + dy * dy);
			if (dist < COLLECT_RADIUS)
			{
				game->sprites[i].collected = 1;
				printf("Collected sprites: %d/%d\n", count_collected(game),
					game->num_sprites);
			}
		}
		i++;
	}
	mark_game_finished(game);
}
