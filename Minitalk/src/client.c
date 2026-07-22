/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 15:06:27 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/08 16:34:33 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft/libft.h"
#include "minitalk.h"
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

volatile int	g_ack = 0;

void	handle_ack(int sig)
{
	(void)sig;
	g_ack = 1;
}

void	send_bit(pid_t pid, int bit)
{
	g_ack = 0;
	if (bit)
		kill(pid, SIGUSR1);
	else
		kill(pid, SIGUSR2);
	while (!g_ack)
		pause();
}

void	send_char(pid_t pid, char c)
{
	int	bit;

	bit = 7;
	while (bit >= 0)
		send_bit(pid, (c >> bit--) & 1);
}

void	send_msg(pid_t pid, char *msg)
{
	int	i;

	i = 0;
	while (msg[i])
		send_char(pid, msg[i++]);
	send_char(pid, '\0');
}

int	main(int ac, char **av)
{
	pid_t	pid;

	if (ac != 3)
		return (write(1, "Usage: ./client <pid> <msg>\n", 29), 1);
	pid = (pid_t)ft_atoi(av[1]);
	if (kill(pid, 0) == -1)
		return (write(1, "Invalid PID\n", 12), 1);
	signal(SIGUSR1, handle_ack);
	send_msg(pid, av[2]);
	return (0);
}
