/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pre_lexing.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:53:31 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:05:22 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include "parsing.h"
#include <stdio.h>
#include <stdlib.h>

void	handle_quote(t_lexer_data *lexer, char *command,
		t_quote_flag *quote_flag)
{
	if (command[lexer->i] == '"' && *quote_flag == NOT_IN_QUOTES)
		*quote_flag = IN_DOUBLE_QUOTES;
	else if (command[lexer->i] == 39 && *quote_flag == NOT_IN_QUOTES)
		*quote_flag = IN_SINGLE_QUOTES;
	else if (command[lexer->i] == '"' && *quote_flag == IN_DOUBLE_QUOTES)
		*quote_flag = NOT_IN_QUOTES;
	else if (command[lexer->i] == 39 && *quote_flag == IN_SINGLE_QUOTES)
		*quote_flag = NOT_IN_QUOTES;
}

int	hanle_dollor_sign(char *command, char **new_command, t_lexer_data *lexer)
{
	if (lexer->quote_flag != IN_SINGLE_QUOTES)
	{
		lexer->i = expand_str(command, new_command, lexer->i, lexer->cache);
		if (lexer->i < 0)
			return (-1);
	}
	else
	{
		*new_command = buffer_add(*new_command, '$');
		if (!(*new_command))
			return (-1);
		lexer->i++;
	}
	return (lexer->i);
}

int	finalize_and_expand(char *command, t_lexer_data *lexer, int start,
		char **new_command)
{
	int	len;

	len = ft_strlen(command);
	if (!command[lexer->i])
	{
		if (add_string_to_buffer(new_command, command, start, &lexer->i) < 0)
			return (-1);
	}
	if (lexer->i < len && command[lexer->i] == '$')
	{
		--lexer->i;
		if (add_string_to_buffer(new_command, command, start, &lexer->i) < 0)
			return (-1);
		lexer->i = hanle_dollor_sign(command, new_command, lexer);
	}
	if (lexer->i < 0)
		return (-1);
	return (lexer->i);
}

int	process_char_and_expand(char *command, char **new_command,
		t_lexer_data *lexer)
{
	int	start;
	int	len;

	len = ft_strlen(command);
	if (lexer->i != IN_SINGLE_QUOTES)
		start = lexer->i;
	while (lexer->i < len && command[lexer->i] != '$' && command[lexer->i])
	{
		handle_quote(lexer, command, &lexer->quote_flag);
		lexer->i++;
	}
	return (finalize_and_expand(command, lexer, start, new_command));
}

char	*pre_lexing(char *command, t_data *cache, int len)
{
	char			*new_command;
	t_lexer_data	*lexer;

	lexer = malloc(sizeof(t_lexer_data));
	if (!lexer)
		return (NULL);
	lexer->cache = cache;
	lexer->i = 0;
	lexer->quote_flag = NOT_IN_QUOTES;
	new_command = malloc(sizeof(char));
	if (!new_command)
		return (NULL);
	new_command[0] = '\0';
	while (lexer->i < len)
	{
		lexer->i = process_char_and_expand(command, &new_command, lexer);
		if (lexer->i < 0)
			return (free(lexer), free(new_command), NULL);
	}
	free(lexer);
	return (new_command);
}
