/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_load_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 15:55:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/13 12:18:14 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	read_line_fd(int fd, char *line, int size)
{
	char	c;
	int		i;
	ssize_t	bytes;

	i = 0;
	bytes = 1;
	while (i < size - 1 && bytes > 0)
	{
		bytes = read(fd, &c, 1);
		if (bytes <= 0)
			break ;
		if (c == '\n')
			break ;
		line[i++] = c;
	}
	if (bytes < 0)
		return (-1);
	if (bytes == 0 && i == 0)
		return (0);
	line[i] = '\0';
	return (1);
}

char	**alloc_map(int map_lines)
{
	char	**map;

	map = malloc(sizeof(char *) * (map_lines + 1));
	if (!map)
		return (NULL);
	return (map);
}

void	free_map(char **map, int count)
{
	while (count-- > 0)
		free(map[count]);
	free(map);
}

int	free_and_fail(char **map, int count)
{
	free_map(map, count);
	return (0);
}
