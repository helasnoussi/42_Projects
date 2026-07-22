/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 00:00:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:07:28 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include <readline/readline.h>
#include <signal.h>

volatile sig_atomic_t	g_sig_status;

int	ft_putc(int c)
{
	ft_putchar_fd(c, 1);
	return (1);
}

void	signal_heredoc(int signum)
{
	(void)signum;
	rl_done = 1;
	g_sig_status = 1;
}

void	signal_handler(int signum)
{
	(void)signum;
	if (rl_readline_state & RL_STATE_READCMD)
	{
		ft_putstr_fd("\n", 2);
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
		g_sig_status = 1;
	}
}
