/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 15:05:31 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/08 16:38:30 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H
# define _POSIX_C_SOURCE 200809L
# define BUFFER_SIZE 16384

# include "../libft/libft.h"
# include "../libftprintf/ft_printf.h"
# include <signal.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <sys/types.h>

typedef struct s_state
{
	unsigned char	c;
	int				bit_index;
	int				receiving;
	char			buffer[BUFFER_SIZE];
	int				buffer_index;
	struct timeval	start;
	struct timeval	end;
}					t_state;

void				print_pid(pid_t pid);
void				send_bit(pid_t pid, int bit);
void				mt_putnbr(long n);
void				send_msg(pid_t pid, char *msg);
void				print_time_and_msg(void);
void				handle_sig(int sig, siginfo_t *info, void *context);
void				send_char(pid_t pid, char c);
void				handle_ack(int sig);

#endif