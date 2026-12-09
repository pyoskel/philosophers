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
# include <stdio.h>    // for printf (The Philosophers' Status Logs)
# include <string.h>   // for memset (Set memory areas to 0)
# include <sys/time.h> // for gettimeofday & struct timeval (Millisecond Clock)
# include <unistd.h>   // for write (Error Messages on fd 2)

typedef struct s_table
{
	int		num_philos;
	long	time_to_die;
	long	time_to_eat;
	long	time_to_sleep;
	int		must_eat_count;
	long	start_time;
}				t_table;

/* parsing.c */
int		parse_args(t_table *table, int ac, char **av);

/* utils.c */
int		error_msg(const char *msg);
long	philo_atol(const char *str);
long	get_time_in_ms(void);

#endif
