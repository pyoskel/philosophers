/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pabartoc <pabartoc@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 11:14:53 by pabartoc          #+#    #+#             */
/*   Updated: 2026/12/11 00:52:31 by pabartoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	join_threads(t_table *table, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(table->philos[i].thread, NULL);
		i++;
	}
}

static int	start_simulation(t_table *table)
{
	int	i;

	i = 0;
	table->start_time = get_time_in_ms();
	while (i < table->num_philos)
	{
		table->philos[i].last_meal_time = table->start_time;
		if (pthread_create(&table->philos[i].thread, NULL,
				philo_routine, &table->philos[i]) != 0)
		{
			pthread_mutex_lock(&table->data_lock);
			table->stop_sim = true;
			pthread_mutex_unlock(&table->data_lock);
			join_threads(table, i);
			return (error_msg("Error: pthread_create failed\n"));
		}
		i++;
	}
	monitor_simulation(table);
	join_threads(table, table->num_philos);
	return (0);
}

int	main(int ac, char **av)
{
	t_table	table;

	if (ac != 5 && ac != 6)
		return (error_msg("Error: wrong number of arguments\n"));
	memset(&table, 0, sizeof(t_table));
	if (parse_args(&table, ac, av) != 0)
		return (1);
	if (init_table(&table) != 0)
		return (1);
	if (start_simulation(&table) != 0)
	{
		clean_table(&table);
		return (1);
	}
	clean_table(&table);
	return (0);
}

// tester for the parsing Part

// printf("Parsed OK -> philos=%d die=%ld eat=%ld sleep=%ld must_eat=%d\n",
// 	table.num_philos, table.time_to_die, table.time_to_eat,
// 	table.time_to_sleep, table.must_eat_count);

// tester for initialize

// printf("Init OK -> %d philos & %d fork-mutexes ready!\n",
// 		table.num_philos, table.num_philos);