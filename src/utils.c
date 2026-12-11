/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pabartoc <pabartoc@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 17:48:54 by pabartoc          #+#    #+#             */
/*   Updated: 2026/12/11 17:48:56 by pabartoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	error_msg(const char *msg)
{
	size_t	len;

	len = 0;
	while (msg[len])
		len++;
	write(2, msg, len);
	return (1);
}

long	philo_atol(const char *str)
{
	long	res;
	int		i;

	res = 0;
	i = 0;
	if (str[i] == '+')
		i++;
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = res * 10 + (str[i] - '0');
		if (res > INT_MAX)
			return (-1);
		i++;
	}
	return (res);
}

long	get_time_in_ms(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) != 0)
		return (-1);
	return ((tv.tv_sec * 1000L) + (tv.tv_usec / 1000L));
}

bool	is_sim_stopped(t_table *table)
{
	bool	stopped;

	pthread_mutex_lock(&table->data_lock);
	stopped = table->stop_sim;
	pthread_mutex_unlock(&table->data_lock);
	return (stopped);
}

void	precise_usleep(long duration_ms, t_table *table)
{
	long	start;

	start = get_time_in_ms();
	while (!is_sim_stopped(table))
	{
		if (get_time_in_ms() - start >= duration_ms)
			break ;
		usleep(500);
	}
}
