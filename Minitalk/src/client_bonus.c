/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 21:30:42 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/06 15:09:26 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft/libft.h"
#include "../libftprintf/ft_printf.h"
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

static int	g_ack_received = 0;
// Variable globale (indique si le serveur a accusé réception)

void	ack_handler(int sig)
{
	(void)sig;
	g_ack_received = 1;
}

// Envoie un caractère bit par bit
void	send_char(pid_t server_pid, unsigned char c)
{
	int	i;
	int	bit;

	i = 7;
	while (i >= 0)
	{
		bit = (c >> i) & 1;
		if (bit == 0)
			kill(server_pid, SIGUSR1);
		else
			kill(server_pid, SIGUSR2);
		while (!g_ack_received)
			pause();
		g_ack_received = 0;
		i--;
	}
}

void	measure_and_send(pid_t server_pid, char *message)
{
	int				elapsed_us;
	struct timeval	start;
	struct timeval	end;

	gettimeofday(&start, NULL);
	while (*message)
		send_char(server_pid, *message++);
	send_char(server_pid, '\0');
	gettimeofday(&end, NULL);
	elapsed_us = (end.tv_sec - start.tv_sec) * 1000000L + (end.tv_usec
			- start.tv_usec);
	write(1, "Message envoyé avec succès !\n", 30);
	ft_printf("Temps de transmission : %d µs\n", elapsed_us);
}

int	main(int argc, char **argv)
{
	pid_t				server_pid;
	char				*message;
	struct sigaction	sa;

	if (argc != 3)
		return (write(2, "Usage: ./client <pid> <message>\n", 33), 1);
	server_pid = (pid_t)ft_atoi(argv[1]);
	if (kill(server_pid, 0) == -1)
		return (write(2, "Erreur : PID server invalide\n", 30), 10);
	message = argv[2];
	if (ft_strlen(message) > 1024)
		return (write(2, "Message trop long\n", 19), 2);
	sa.sa_handler = &ack_handler;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	measure_and_send(server_pid, message);
	return (0);
}

/* Le serveur récupère le PID du client et l’enregistre dans
g_client_pid.Après réception d’un caractère (ou fin de message),
il envoie un signal SIGUSR1 au client.
Le client installe un handler ack_handler pour ce signal,
qui met une variable g_ack_received à 1.
Le client attend (avec pause()) l’accusé de réception avant d’envoyer
le caractère suivant.*/