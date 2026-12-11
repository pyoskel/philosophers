/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pabartoc <pabartoc@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 17:48:31 by pabartoc          #+#    #+#             */
/*   Updated: 2026/12/11 17:48:34 by pabartoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	destroy_forks(t_table *table, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_mutex_destroy(&table->forks[i]);
		i++;
	}
}

static int	init_mutexes(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->num_philos)
	{
		if (pthread_mutex_init(&table->forks[i], NULL) != 0)
		{
			destroy_forks(table, i);
			return (1);
		}
		i++;
	}
	if (pthread_mutex_init(&table->write_lock, NULL) != 0)
	{
		destroy_forks(table, table->num_philos);
		return (1);
	}
	if (pthread_mutex_init(&table->data_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&table->write_lock);
		destroy_forks(table, table->num_philos);
		return (1);
	}
	return (0);
}

static void	init_philos(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->num_philos)
	{
		table->philos[i].id = i + 1;
		table->philos[i].meals_eaten = 0;
		table->philos[i].last_meal_time = table->start_time;
		table->philos[i].left_fork = &table->forks[i];
		table->philos[i].right_fork = &table->forks[(i + 1)
			% table->num_philos];
		table->philos[i].table = table;
		i++;
	}
}

int	init_table(t_table *table)
{
	table->stop_sim = false;
	table->forks = malloc(sizeof(pthread_mutex_t) * table->num_philos);
	if (!table->forks)
		return (error_msg("Error: malloc failed for forks\n"));
	table->philos = malloc(sizeof(t_philo) * table->num_philos);
	if (!table->philos)
	{
		free(table->forks);
		return (error_msg("Error: malloc failed for philos\n"));
	}
	if (init_mutexes(table) != 0)
	{
		free(table->forks);
		free(table->philos);
		return (error_msg("Error: mutex init failed\n"));
	}
	init_philos(table);
	return (0);
}

void	clean_table(t_table *table)
{
	destroy_forks(table, table->num_philos);
	pthread_mutex_destroy(&table->write_lock);
	pthread_mutex_destroy(&table->data_lock);
	free(table->forks);
	free(table->philos);
}
