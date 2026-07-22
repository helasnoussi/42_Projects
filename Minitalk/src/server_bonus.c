/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 15:48:07 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/06 15:05:38 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft/libft.h"
#include "../libftprintf/ft_printf.h"
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

static int	g_client_pid = 0; // Variable globale (utilisée pour envoyer l'ACK)

void	measure_time(int mode)
{
	long					elapsed_us;
	static struct timeval	start;
	static struct timeval	end;

	if (mode == 0)
		gettimeofday(&start, NULL);
	else if (mode == 1)
	{
		gettimeofday(&end, NULL);
		elapsed_us = (end.tv_sec - start.tv_sec) * 1000000L + (end.tv_usec
				- start.tv_usec);
		elapsed_us = elapsed_us / 1000;
		write(1, "\nMessage terminé.\n", 18);
		ft_printf("Temps de réception : %d µs\n", elapsed_us);
	}
}

void	process_char(uint8_t *current_char, int *bits_received,
		int *msg_started)
{
	if (*current_char == '\0')
	{
		measure_time(1);
		*msg_started = 0;
	}
	else
		ft_putchar(*current_char);
	*current_char = 0;
	*bits_received = 0;
}

void	handle_signal(int sig, siginfo_t *info, void *context)
{
	static uint8_t	current_char = 0;
	static int		bits_received = 0;
	static int		message_started = 0;

	(void)context;
	g_client_pid = info->si_pid;
	if (!message_started)
	{
		measure_time(0);
		message_started = 1;
	}
	current_char <<= 1;
	if (sig == SIGUSR2)
		current_char |= 1;
	bits_received++;
	if (bits_received == 8)
		process_char(&current_char, &bits_received, &message_started);
	kill(g_client_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	sa;

	write(1, "PID Serveur : ", 14);
	ft_printf("%d\n", getpid());
	sa.sa_sigaction = &handle_signal;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
		pause();
	return (0);
}
