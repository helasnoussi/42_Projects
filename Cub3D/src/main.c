/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mapodevi <mapodevi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:05:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/26 11:32:46 by mapodevi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	ft_check_ext(char *map_name, char *extension)
{
	int		len_map;
	int		len_ext;
	char	*file_name;

	if (!map_name || !extension)
		return (0);
	file_name = ft_strrchr(map_name, '/');
	if (file_name)
		file_name++;
	else
		file_name = map_name;
	if (file_name[0] == '.')
		return (0);
	len_map = ft_strlen(file_name);
	len_ext = ft_strlen(extension);
	if (len_map <= len_ext)
		return (0);
	if (ft_strncmp(file_name + len_map - len_ext, extension, len_ext) != 0)
		return (0);
	return (1);
}

static void	ft_check_env(char **env)
{
	int	i;

	if (!*env)
	{
		ft_putstr_fd("Error : no environment found\n", STDERR_FILENO);
		exit(EXIT_FAILURE);
	}
	i = 0;
	while (env[i])
	{
		if (ft_strncmp("DISPLAY", env[i], ft_strlen("DISPLAY")) == 0)
			return ;
		else
			i++;
	}
	ft_putstr_fd("Error : no display found\n", STDERR_FILENO);
	exit(EXIT_FAILURE);
}

int	main(int ac, char **av, char **env)
{
	if (ac != 2)
		return (ft_putstr_fd("Error : wrong usage, should be "
				"./cub3d <[map].cub>\n", STDERR_FILENO), 1);
	ft_check_env(env);
	if (!ft_check_ext(av[1], ".cub"))
		return (ft_putstr_fd("Error : extension should be "
				"a .cub\n", STDERR_FILENO), 1);
	return (game_run(av));
}
