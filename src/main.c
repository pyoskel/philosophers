/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pabartoc <pabartoc@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 11:14:53 by pabartoc          #+#    #+#             */
/*   Updated: 2026/12/09 21:53:48 by pabartoc         ###   ########.fr       */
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
	printf("Parsed OK -> philos=%d die=%ld eat=%ld sleep=%ld must_eat=%d\n",
		table.num_philos, table.time_to_die, table.time_to_eat,
		table.time_to_sleep, table.must_eat_count);								// for debugging
	return (0);
}
