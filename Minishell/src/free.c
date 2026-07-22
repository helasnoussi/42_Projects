/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 15:22:54 by smarceny          #+#    #+#             */
/*   Updated: 2026/01/05 16:04:02 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <readline/readline.h>
#include "minishell.h"
#include "parsing.h"
#include "execution.h"

void	free_2d_array(char **arr)
{
	int	size;

	if (!arr)
		return ;
	size = check_arg_amount(arr) - 1;
	while (size != -1)
	{
		if (arr[size])
			free(arr[size]);
		size--;
	}
	free(arr);
}

void	free_token_list(t_token *token_list_head)
{
	t_token	*temp_token;

	while (token_list_head)
	{
		if (token_list_head->content)
			free(token_list_head->content);
		temp_token = token_list_head;
		token_list_head = token_list_head->next;
		free(temp_token);
	}
}

void	free_commands(t_cmd *commands)
{
	t_cmd	*next_node;

	if (!commands)
		return ;
	next_node = commands->next;
	while (commands)
	{
		free_2d_array(commands->argv);
		if (commands->filename)
		{
			unlink(commands->filename);
			free(commands->filename);
		}
		free(commands);
		commands = next_node;
		if (commands)
			next_node = commands->next;
	}
}

void	close_cache_fds(t_data *cache)
{
	if (cache->v_stdin != -1)
		close(cache->v_stdin);
	if (cache->v_stdout != -1)
		close(cache->v_stdout);
	cache->v_stdin = -1;
	cache->v_stdout = -1;
}

void	free_cache(t_data *cache, int free_all)
{
	if (cache->msg)
		free(cache->msg);
	if (cache->user_name && free_all)
		free(cache->user_name);
	if (cache->token_head)
		free_token_list(cache->token_head);
	if (cache->commands)
		free_commands(cache->commands);
	if (cache->envp && free_all)
		free_2d_array(cache->envp);
	if (cache->exp_envp && free_all)
		free_2d_array(cache->exp_envp);
	if (free_all)
	{
		rl_clear_history();
		close_cache_fds(cache);
	}
	cache->msg = NULL;
	cache->token_head = NULL;
	cache->commands = NULL;
}
