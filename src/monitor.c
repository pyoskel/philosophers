/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pabartoc <pabartoc@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 17:57:13 by pabartoc          #+#    #+#             */
/*   Updated: 2026/12/11 19:10:56 by pabartoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static bool	announce_death(t_table *table, int i)
{
	long	now;

	pthread_mutex_lock(&table->write_lock);
	pthread_mutex_lock(&table->data_lock);
	now = get_time_in_ms();
	if (now - table->philos[i].last_meal_time >= table->time_to_die)
	{
		table->stop_sim = true;
		pthread_mutex_unlock(&table->data_lock);
		printf("%ld %d died\n", now - table->start_time,
			table->philos[i].id);
		pthread_mutex_unlock(&table->write_lock);
		return (true);
	}
	pthread_mutex_unlock(&table->data_lock);
	pthread_mutex_unlock(&table->write_lock);
	return (false);
}

static bool	check_philo_death(t_table *table, int i)
{
	long	last_meal;

	pthread_mutex_lock(&table->data_lock);
	last_meal = table->philos[i].last_meal_time;
	pthread_mutex_unlock(&table->data_lock);
	if (get_time_in_ms() - last_meal >= table->time_to_die)
		return (announce_death(table, i));
	return (false);
}

static bool	all_philos_full(t_table *table)
{
	int	i;
	int	full_count;

	if (table->must_eat_count == -1)
		return (false);
	full_count = 0;
	i = 0;
	pthread_mutex_lock(&table->data_lock);
	while (i < table->num_philos)
	{
		if (table->philos[i].meals_eaten >= table->must_eat_count)
			full_count++;
		i++;
	}
	if (full_count == table->num_philos)
	{
		table->stop_sim = true;
		pthread_mutex_unlock(&table->data_lock);
		return (true);
	}
	pthread_mutex_unlock(&table->data_lock);
	return (false);
}

void	monitor_simulation(t_table *table)
{
	int	i;

	while (!is_sim_stopped(table))
	{
		i = 0;
		while (i < table->num_philos)
		{
			if (check_philo_death(table, i))
				return ;
			i++;
		}
		if (all_philos_full(table))
			return ;
		usleep(1000);
	}
}
