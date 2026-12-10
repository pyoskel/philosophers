/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pabartoc <pabartoc@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 11:14:53 by pabartoc          #+#    #+#             */
/*   Updated: 2026/12/10 18:29:57 by pabartoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_table	table;

	if (ac != 5 && ac != 6)
		return (error_msg("Error: wrong number of arguments\n"));
	memset(&table, 0, sizeof(t_table));
	if (parse_args(&table, ac, av) != 0)
		return (1);
	table.start_time = get_time_in_ms();
	if (init_table(&table) != 0)
		return (1);
	printf("Init OK -> %d philos & %d fork-mutexes ready!\n",
		table.num_philos, table.num_philos);
	clean_table(&table);
	return (0);
}

// tester for the parsing Part

// printf("Parsed OK -> philos=%d die=%ld eat=%ld sleep=%ld must_eat=%d\n",
// 	table.num_philos, table.time_to_die, table.time_to_eat,
// 	table.time_to_sleep, table.must_eat_count);