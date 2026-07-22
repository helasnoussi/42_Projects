/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 09:50:35 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/29 19:22:09 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*read_and_add(int fd, char *stock, char *buffer)
{
	int		bytes_read;
	char	*temp;

	while (!ft_strchr(stock, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free(buffer), free(stock), NULL);
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		temp = ft_strjoin(stock, buffer);
		if (!temp)
			return (free(buffer), free(stock), NULL);
		stock = temp;
	}
	free(buffer);
	return (stock);
}

static char	*read_stock(int fd, char *stock)
{
	char	*buffer;

	if (!stock)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(stock), NULL);
	return (read_and_add(fd, stock, buffer));
}

static char	*extract_line(char *stock)
{
	char	*line;
	int		i;

	i = 0;
	line = 0;
	if (!stock || stock[0] == '\0')
		return (NULL);
	while (stock[i] && stock[i] != '\n')
		i++;
	if (stock[i] == '\n')
		i++;
	line = ft_substr(stock, 0, i);
	if (!line)
		return (NULL);
	return (line);
}

static char	*clean_stock(char *stock)
{
	int		i;
	char	*new_stock;

	i = 0;
	if (!stock)
		return (NULL);
	while (stock[i] && stock[i] != '\n')
		i++;
	if (!stock[i])
	{
		free(stock);
		return (NULL);
	}
	new_stock = ft_strdup(stock + i + 1);
	free(stock);
	return (new_stock);
}

char	*get_next_line(int fd)
{
	static char	*stock[MAX_FD];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= MAX_FD)
		return (NULL);
	if (!stock[fd])
		stock[fd] = ft_strdup("");
	stock[fd] = read_stock(fd, stock[fd]);
	if (!stock[fd])
		return (NULL);
	line = extract_line(stock[fd]);
	if (!line)
		return (free(stock[fd]), stock[fd] = NULL, NULL);
	stock[fd] = clean_stock(stock[fd]);
	return (line);
}
