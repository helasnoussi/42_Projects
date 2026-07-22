/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 00:00:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:09:55 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "libft.h"
#include "minishell.h"
#include <signal.h>
#include <stdlib.h>

void	initialization(t_data *cache, int argc, char **argv, char **envp)
{
	char	*username;

	(void)argc;
	(void)argv;
	cache->envp = NULL;
	g_sig_status = 0;
	cache->commands = NULL;
	cache->token_head = NULL;
	cache->status = 0;
	cache->v_stdin = -1;
	cache->v_stdout = -1;
	username = getenv("USER");
	if (!username)
		return ;
	username = ft_strdup(username);
	if (!username)
		return ;
	cache->user_name = ft_strjoin_free(username, "$ ");
	cache->envp = cpy_2d_array(envp);
	cache->exp_envp = create_export_envp(cache->envp);
	signal(SIGQUIT, SIG_IGN);
	signal(SIGINT, &signal_handler);
}
