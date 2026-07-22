/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 14:34:35 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/27 12:15:38 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <errno.h>
# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

# define RED "\033[1;31m"
# define GREEN "\033[1;32m"
# define WHITE "\033[1;37m"
# define RESET "\033[0m"

# define DEBUG_MODE 0

typedef enum e_status
{
	EATING,
	SLEEPING,
	THINKING,
	TAKE_FIRST_FORK,
	TAKE_SECOND_FORK,
	DIED,
}						t_philo_status;

typedef enum e_opcode
{
	LOCK,
	UNLOCK,
	INIT,
	DESTROY,
	CREATE,
	JOIN,
	DETACH
}						t_opcode;

typedef enum e_time_code
{
	SECOND,
	MILLISECOND,
	MICROSECOND,
}						t_time_code;

typedef pthread_mutex_t	t_mutex;

typedef struct s_fork
{
	t_mutex				fork;
	int					fork_id;
}						t_fork;

typedef struct s_dinner	t_dinner;
typedef struct s_philos	t_philo;

struct					s_dinner
{
	long				philo_nbr;
	long				time_to_die;
	long				time_to_eat;
	long				time_to_sleep;
	long				nbr_limit_meals;
	long				start_simulation;
	bool				end_simulation;
	bool				all_threads_ready;
	long				threads_running_nbr;
	pthread_t			monitor;
	t_mutex				dinner_mutex;
	t_mutex				write_mutex;
	t_fork				*forks;
	t_philo				*philos;
};

struct					s_philos
{
	int					id;
	long				counter_meals;
	long				last_meal_time;
	bool				full;
	t_fork				*first_fork;
	t_fork				*second_fork;
	pthread_t			thread_id;
	t_mutex				philo_mutex;
	t_dinner			*dinner;
};
void					write_status(t_philo_status status, t_philo *philo,
							bool debug);
void					philo_usleep(long usec, t_dinner *dinner);
void					smart_sleep(long remaining, long start, long usec);
void					wait_all_threads(t_dinner *dinner);
void					error_exit(const char *error);
void					parse_dinner(struct s_dinner *dinner, char **argv);
void					init(struct s_dinner *dinner);
void					meal_start(t_dinner *dinner);
void					clean(struct s_dinner *dinner);
void					mutex_handle(t_mutex *mutex, t_opcode opcode);
void					*philo_malloc(size_t bytes);
void					thread_handle(pthread_t *thread,
							void *(*start_routine)(void *), void *data,
							t_opcode opcode);
void					let_bool(t_mutex *mutex, bool *dest, bool value);
void					let_long(t_mutex *mutex, long *dest, long value);
bool					end_simulation(t_dinner *dinner);
bool					taker_bool(t_mutex *mutex, bool *value);
long					taker_long(t_mutex *mutex, long *value);
long					gettime(t_time_code time_code);
bool					all_threads_running(t_mutex *mutex, long *threads,
							long philo_nbr);
void					increase_long(t_mutex *mutex, long *value);
void					clean_fonction(t_dinner *dinner);
void					thinking_fonction(t_philo *philo,
							bool before_simulation);
void					re_synchronize_philos(t_philo *philo);
void					eating(t_philo *philo);
#endif