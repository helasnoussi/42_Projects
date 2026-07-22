/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_operator.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:44:12 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:18:04 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <stdlib.h>
#include <unistd.h>

t_operator_type	get_reddirection_type(const char *buffer, int len)
{
	if (len == 1 && buffer[0] == '<')
		return (REDDIRECTION_IN);
	if (len == 1 && buffer[0] == '>')
		return (REDDIRECTION_OUT);
	if (len == 2 && buffer[0] == '<' && buffer[1] == '<')
		return (HEREDOC);
	if (len == 2 && buffer[0] == '>' && buffer[1] == '>')
		return (APPEND);
	return (NONE);
}

t_operator_type	is_operator(const char *buffer)
{
	if (buffer[0] == '|' && buffer[1] == '|')
		return (OR);
	else if (buffer[0] == '|')
		return (PIPE);
	else if (buffer[0] == '&' && buffer[1] == '&')
		return (AND);
	else if (buffer[0] == '(')
		return (PARENTHESIS_OPEN);
	else if (buffer[0] == ')')
		return (PARENTHESIS_CLOSE);
	else if ((buffer[0] == '>' && buffer[1] == '>') || (buffer[0] == '<'
			&& buffer[1] == '<'))
		return (get_reddirection_type(buffer, 2));
	else if (buffer[0] == '<' || buffer[0] == '>')
		return (get_reddirection_type(buffer, 1));
	else
		return (NONE);
}

int	handle_redirection_token(char *command, int i, t_token **current_token)
{
	if ((command[i] == '<' && command[i + 1] == '<') || (command[i] == '>'
			&& command[i + 1] == '>'))
		create_operator_token(current_token, command, &i, 2);
	else if (command[i] == '<' || command[i] == '>')
		create_operator_token(current_token, command, &i, 1);
	if ((*current_token)->next)
		(*current_token) = (*current_token)->next;
	return (i);
}

int	handle_operator_token(char *buffer, int i, t_token **current_token,
		t_operator_type operator_type)
{
	if (operator_type == PARENTHESIS_OPEN || operator_type == PARENTHESIS_CLOSE
		|| operator_type == PIPE)
		return (create_operator_token(current_token, buffer, &i, 1), i);
	else if (operator_type == OR || operator_type == AND)
		return (create_operator_token(current_token, buffer, &i, 2), i);
	else
		return (handle_redirection_token(buffer, i, current_token));
	(*current_token)->operator_type = operator_type;
	return (0);
}

void	create_operator_token(t_token **current_token, char *command, int *i,
		int size)
{
	t_operator_type	operator_type;

	operator_type = is_operator(&command[*i]);
	if ((*current_token)->content == NULL)
	{
		(*current_token)->content = extract_operator(&command[*i], size);
		(*current_token)->token_type = OPERATOR;
		(*current_token)->operator_type = operator_type;
	}
	else
		add_operator_token(current_token, command, i, operator_type);
	if ((*current_token)->next)
		(*current_token) = (*current_token)->next;
	*i += size;
}
