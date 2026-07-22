/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:46:16 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:07:36 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "libft.h"
#include "minishell.h"
#include "parsing.h"
#include <readline/history.h>
#include <readline/readline.h>
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

void	process_input(t_data *cache)
{
	if (g_sig_status == 1)
	{
		cache->status = 130;
		g_sig_status = 0;
	}
	if (cache->msg == NULL)
		clean_exit(cache, cache->status);
	if (cache->msg[0] != '\0')
		add_history(cache->msg);
	cache->commands = parse(cache);
	if (cache->commands)
		which_exec_case(cache);
	unlink(".heredoc.tmp");
	free_cache(cache, 0);
}

int	main(int argc, char **argv, char **envp)
{
	t_data	cache;

	initialization(&cache, argc, argv, envp);
	if (isatty(0))
		print_banner();
	while (1)
	{
		if (isatty(0))
			cache.msg = readline(cache.user_name);
		else
			cache.msg = get_next_line(0);
		process_input(&cache);
	}
	return (0);
}
