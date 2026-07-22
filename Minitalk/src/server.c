/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 15:06:45 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/06 14:35:39 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"
#include <signal.h>
#include <stdio.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

static t_state	g_state = {0};
// declare et initialise une variable globale statique g_state de type t_state
// (structure pour stocker l’état du serveur)

void	mt_putnbr(long n)
{
	char	buf[20];
	int		i;

	i = 19;
	buf[i--] = '\n';
	if (n == 0)
		buf[i--] = '0';
	while (n > 0)
	{
		buf[i--] = (n % 10) + '0';
		n /= 10;
	}
	write(1, &buf[i + 1], 19 - i);
}

void	print_time_and_msg(void)
{
	long	elapsed;

	gettimeofday(&g_state.end, NULL);
	elapsed = (g_state.end.tv_sec - g_state.start.tv_sec) * 1000000L;
	elapsed += (g_state.end.tv_usec - g_state.start.tv_usec);
	write(1, "\nMessage: ", 10);
	if (g_state.buffer_index > 0)
		write(1, g_state.buffer, g_state.buffer_index);
	write(1, "\nTemps (µs): ", 13);
	mt_putnbr(elapsed);
	g_state.buffer_index = 0;
	g_state.bit_index = 0;
	g_state.receiving = 0;
	g_state.c = 0;
}

void	handle_sig(int sig, siginfo_t *info, void *context)
{
	pid_t	client;

	(void)context;
	client = info->si_pid;
	if (g_state.bit_index == 0 && !g_state.receiving)
	{
		gettimeofday(&g_state.start, NULL);
		g_state.receiving = 1;
	}
	if (sig == SIGUSR1)
		g_state.c |= (1 << (7 - g_state.bit_index));
	g_state.bit_index++;
	if (g_state.bit_index == 8)
	{
		if (g_state.c == '\0')
			print_time_and_msg();
		else if (g_state.buffer_index < BUFFER_SIZE)
			g_state.buffer[g_state.buffer_index++] = g_state.c;
		g_state.c = 0;
		g_state.bit_index = 0;
	}
	kill(client, SIGUSR1);
}

void	print_pid(pid_t pid)
{
	char	buf[20];
	int		i;

	i = 19;
	buf[i--] = '\n';
	if (pid == 0)
		buf[i--] = '0';
	while (pid > 0)
	{
		buf[i--] = (pid % 10) + '0';
		pid /= 10;
	}
	write(1, "PID: ", 5);
	write(1, &buf[i + 1], 19 - i);
}

int	main(void)
{
	struct sigaction	sa;

	print_pid(getpid());
	sa.sa_sigaction = handle_sig;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
		pause();
	return (0);
}
