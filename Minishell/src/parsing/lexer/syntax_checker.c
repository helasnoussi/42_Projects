/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_checker.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:52:17 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:05:22 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <unistd.h>
#include "libft.h"

static void	syntax_error(t_token *token)
{
	write(2, "minishell: syntax error near unexpected token `", 47);
	if (token && token->content)
		write(2, token->content, ft_strlen(token->content));
	else
		write(2, "newline", 7);
	write(2, "'\n", 2);
}

static int	syntax_test(t_token *current)
{
	if (current->operator_type != HEREDOC
		&& current->operator_type != APPEND
		&& current->operator_type != REDDIRECTION_IN
		&& current->operator_type != REDDIRECTION_OUT
		&& current->next
		&& (current->operator_type != NONE
			&& current->next->operator_type != REDDIRECTION_IN
			&& current->next->operator_type != HEREDOC
			&& current->next->operator_type != APPEND
			&& current->next->operator_type != REDDIRECTION_OUT)
		&& current->operator_type != PARENTHESIS_CLOSE
		&& current->next->operator_type != NONE
		&& current->next->operator_type != PARENTHESIS_OPEN)
		return (syntax_error(current->next), -1);
	if (current->next && (current->operator_type == PARENTHESIS_OPEN
			|| current->operator_type == PARENTHESIS_CLOSE)
		&& (current->next->operator_type == PARENTHESIS_CLOSE
			|| current->next->operator_type == PARENTHESIS_OPEN))
		return (syntax_error(current->next), -1);
	return (1);
}

int	syntax_checker(t_token *start)
{
	t_token	*current;
	t_token	*last;

	current = start;
	if (is_content_empty(start->content))
		return (-1);
	if (start->operator_type != NONE && start->operator_type
		!= PARENTHESIS_OPEN && start->operator_type != HEREDOC
		&& start->operator_type != APPEND
		&& start->operator_type != REDDIRECTION_IN
		&& start->operator_type != REDDIRECTION_OUT)
		return (syntax_error(start), -1);
	while (current != NULL)
	{
		if (syntax_test(current) < 0)
			return (-1);
		last = current;
		current = current->next;
	}
	if (last->operator_type != NONE && last->operator_type != PARENTHESIS_CLOSE)
		return (syntax_error(last), -1);
	return (1);
}
