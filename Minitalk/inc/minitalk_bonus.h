/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk_bonus.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 15:16:57 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/05 17:40:14 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_BONUS_H
# define MINITALK_BONUS_H
# define BUFFER_SIZE 16384

# include <stdint.h>
# include <stdio.h>
# include <signal.h>
# include <unistd.h>
# include <stdlib.h>
# include <sys/types.h>
# include <sys/time.h>
# include "../libft/libft.h"
# include "../libftprintf/ft_printf.h"

typedef struct s_state
{
	unsigned char	c;
	int				bit_index;
	pid_t			client_pid;
	int				receiving_pid;
	int				pid_index;
	char			pid_str[12];
	struct timeval	start;
	struct timeval	end;
	char			buffer[BUFFER_SIZE];
	int				buffer_index;
	int				receiving;
}					t_state;

void	measure_time(int mode);
void	process_char(uint8_t *current_char, int *bits_received,
			int *msg_started);
void	handle_signal(int sig, siginfo_t *info, void *context);
void	send_message(pid_t pid, char *msg);
void	send_char(pid_t pid, unsigned char c);
void	ack_handler(int sig);

#endif
