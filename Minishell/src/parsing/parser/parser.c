/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:52:44 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/09 17:52:49 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parsing.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "libft.h"

void	*get_command(t_token *start)
{
	t_cmd			*command;
	char			**argv;
	t_token			*operator;

	command = command_init();
	if (!command)
		return (NULL);
	operator = has_reddirection_or_pipe(start);
	argv = get_argv(start, operator);
	if (!argv)
		return (NULL);
	command->argv = argv;
	if (operator == NULL)
	{
		command->next = NULL;
		command->operator_type = NONE;
	}
	else
	{
		command->operator_type = operator->operator_type;
		command->next = get_command(operator->next);
	}
	return (command);
}

int	expand_token_list(t_data *cache)
{
	t_token	*current;
	char	*old_content;

	if (is_content_empty(cache->token_head->content))
		return (-1);
	current = cache->token_head;
	while (current)
	{
		if (current->token_type == WORD)
		{
			old_content = current->content;
			if (!current->content)
				return (-1);
			current->content = pre_lexing(current->content,
					cache, ft_strlen(current->content));
			free(old_content);
			if (!current->content)
				return (-1);
		}
		current = current->next;
	}
	return (0);
}

void	print_token(t_token *token)
{
	while (token)
	{
		printf("%s ", token->content);
		token = token->next;
	}
	printf("\n");
}

t_cmd	*parse(t_data *cache)
{
	t_token	*cleaned;

	cache->token_head = get_token_list(cache->msg,
			ft_strlen(cache->msg), cache);
	if (!cache->token_head)
		return (NULL);
	if (!cache->envp || !(*cache->envp))
		return (NULL);
	if (expand_token_list(cache) < 0)
		return (NULL);
	cleaned = token_quote_cleanup(cache->token_head);
	if (!cleaned)
		return (NULL);
	cache->token_head = cleaned;
	if (!cache->token_head->content)
		return (NULL);
	if (syntax_checker(cache->token_head) < 0)
		return (NULL);
	cache->commands = get_command(cache->token_head);
	if (!cache->commands)
		return (NULL);
	return (cache->commands);
}
