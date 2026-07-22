/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mapodevi <mapodevi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:05:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/12 20:42:22 by mapodevi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	parse_cub_file(t_game *game, const char *filename, char ***out_map);

int	init_map(t_game *game, const char *cub_file)
{
	char	**map;
	int		i;

	map = NULL;
	if (!cub_file || !parse_cub_file(game, cub_file, &map))
		return (1);
	game->map = (const char **)map;
	game->map_h = 0;
	game->map_w = 0;
	i = 0;
	while (game->map[i])
	{
		if ((int)ft_strlen(game->map[i]) > game->map_w)
			game->map_w = ft_strlen(game->map[i]);
		game->map_h++;
		i++;
	}
	return (0);
}
