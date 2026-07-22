/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:48:23 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/09 17:48:30 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "libft.h"
#include "parsing.h"
#include <stdlib.h>

static int	token_init(t_quote_flag *quote_flag,
	t_token **token_list_head, char **buffer)
{
	(*token_list_head) = malloc(sizeof(t_token));
	if (!(*token_list_head))
		return (-2);
	(*token_list_head)->operator_type = NONE;
	(*token_list_head)->content = NULL;
	(*token_list_head)->next = NULL;
	*quote_flag = NOT_IN_QUOTES;
	*buffer = malloc(sizeof(char));
	if (!*buffer)
		return (-1);
	(*buffer)[0] = '\0';
	return (0);
}

static int	process_char(char **command, t_token **current_token,
	char **buffer, t_lexer_data *lexer_data)
{
	t_operator_type	operator_type;

	operator_type = is_operator(&(*command)[lexer_data->i]);
	while (operator_type != NONE && lexer_data->quote_flag == NOT_IN_QUOTES)
	{
		flush_buffer_to_token(current_token, buffer);
		lexer_data->i = handle_operator_token(*command, lexer_data->i,
				current_token, operator_type);
		operator_type = is_operator(&(*command)[lexer_data->i]);
	}
	if (populate_buffer((*command)[lexer_data->i],
		&lexer_data->quote_flag, buffer) < 0)
		return (-1);
	if ((ft_isspace((*command)[lexer_data->i])
		&& lexer_data->quote_flag == NOT_IN_QUOTES)
		|| !(*command)[lexer_data->i] || !(*command)[lexer_data->i + 1])
		flush_buffer_to_token(current_token, buffer);
	lexer_data->i++;
	return (0);
}

t_token	*get_token_list(char *command, int len, t_data *cache)
{
	t_token			*token_list_head;
	t_token			*current_token;
	t_lexer_data	lexer_data;
	char			*buffer;

	if (token_init(&lexer_data.quote_flag, &token_list_head, &buffer) < 0)
		return (NULL);
	current_token = token_list_head;
	lexer_data.i = 0;
	lexer_data.cache = cache;
	while (lexer_data.i < len)
	{
		if (process_char(&command, &current_token,
				&buffer, &lexer_data) < 0)
			return (free(buffer), NULL);
	}
	free(buffer);
	return (token_list_head);
}
