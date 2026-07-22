/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_buffer.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:52:25 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:05:22 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include "libft.h"

int	is_content_empty(char *buffer)
{
	int	i;

	i = 0;
	if (!buffer)
		return (1);
	while (buffer[i])
	{
		if (!ft_isspace(buffer[i]))
			return (0);
		i++;
	}
	return (1);
}

void	flush_buffer_to_token(t_token **current_token, char **buffer)
{
	if ((*current_token)->content == NULL && !is_content_empty(*buffer))
	{
		(*current_token)->content = ft_strdup(*buffer);
		(*current_token)->next = NULL;
		(*current_token)->token_type = WORD;
		(*current_token)->operator_type = NONE;
	}
	else if (!is_content_empty(*buffer))
	{
		(*current_token)->next = create_token(*buffer,
				WORD);
		if (!(*current_token)->next)
			return ;
		*current_token = (*current_token)->next;
	}
	*(buffer)[0] = '\0';
}

int	populate_buffer(char c, t_quote_flag *quote_flag, char **buffer)
{
	if (c == '"' && *quote_flag == NOT_IN_QUOTES)
		*quote_flag = IN_DOUBLE_QUOTES;
	else if (c == 39 && *quote_flag == NOT_IN_QUOTES)
		*quote_flag = IN_SINGLE_QUOTES;
	else if (c == '"' && *quote_flag == IN_DOUBLE_QUOTES)
		*quote_flag = NOT_IN_QUOTES;
	else if (c == 39 && *quote_flag == IN_SINGLE_QUOTES)
		*quote_flag = NOT_IN_QUOTES;
	if (!ft_isspace(c) || (ft_isspace(c)
			&& (*quote_flag == IN_SINGLE_QUOTES
				|| *quote_flag == IN_DOUBLE_QUOTES)))
		*buffer = buffer_add(*buffer, c);
	if (!*buffer)
		return (-1);
	return (0);
}

char	*buffer_add(char *buffer, char c)
{
	int		len;
	char	*new_buffer;

	if (!buffer)
		return (NULL);
	len = ft_strlen(buffer);
	new_buffer = malloc((len + 2) * sizeof(char));
	if (!new_buffer)
		return (NULL);
	ft_strlcpy(new_buffer, buffer, len + 1);
	new_buffer[len] = c;
	new_buffer[len + 1] = '\0';
	free(buffer);
	return (new_buffer);
}
