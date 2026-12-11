/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pabartoc <pabartoc@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 10:01:49 by pabartoc          #+#    #+#             */
/*   Updated: 2026/12/09 10:57:45 by pabartoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>   // for INT_MAX (Overflow-Check during Parsing)
# include <pthread.h>  // for pthread_t, pthread_mutex_t & mutex functions
# include <stdbool.h>  // for bool (stop_sim flag)
# include <stdio.h>    // for printf (The Philosophers' Status Logs)
# include <stdlib.h>   // for malloc, free (Heap memory for philos & forks)
# include <string.h>   // for memset (Set memory areas to 0)
# include <sys/time.h> // for gettimeofday & struct timeval (Millisecond Clock)
# include <unistd.h>   // for write (Error Messages on fd 2), usleep (break)

typedef struct s_philo	t_philo;

typedef struct s_table
{
	int				num_philos;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat_count;
	long			start_time;
	bool			stop_sim;
	pthread_mutex_t	*forks;
	pthread_mutex_t	write_lock;
	pthread_mutex_t	data_lock;
	t_philo			*philos;
}					t_table;

typedef struct s_philo
{
	int				id;
	pthread_t		thread;
	int				meals_eaten;
	long			last_meal_time;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_table			*table;
}					t_philo;

/* parsing.c */
int		parse_args(t_table *table, int ac, char **av);

/* init.c */
int		init_table(t_table *table);
void	clean_table(t_table *table);

/* routine.c */
void	print_status(t_philo *philo, const char *status);
void	*philo_routine(void *arg);

/* monitor.c */
void	monitor_simulation(t_table *table);

/* utils.c */
int		error_msg(const char *msg);
long	philo_atol(const char *str);
long	get_time_in_ms(void);
bool	is_sim_stopped(t_table *table);
void	precise_usleep(long duration_ms, t_table *table);

#endif
