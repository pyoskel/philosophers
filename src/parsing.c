/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pabartoc <pabartoc@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 11:15:08 by pabartoc          #+#    #+#             */
/*   Updated: 2026/12/08 15:11:15 by pabartoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_valid_number(const char *str)
{
	int	i;

	i = 0;
	if (!str || str[i] == '\0')
		return (0);
	if (str[i] == '+')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static long	parse_positive_value(const char *str)
{
	long	val;

	if (!is_valid_number(str))
		return (-1);
	val = philo_atol(str);
	if (val <= 0)
		return (-1);
	return (val);
}

int	parse_args(t_table *table, int ac, char **av)
{
	table->num_philos = (int)parse_positive_value(av[1]);
	table->time_to_die = parse_positive_value(av[2]);
	table->time_to_eat = parse_positive_value(av[3]);
	table->time_to_sleep = parse_positive_value(av[4]);
	if (table->num_philos <= 0 || table->time_to_die <= 0
		|| table->time_to_eat <= 0 || table->time_to_sleep <= 0)
		return (error_msg("Error: arguments must be positive integers\n"));
	if (ac == 6)
	{
		table->must_eat_count = (int)parse_positive_value(av[5]);
		if (table->must_eat_count <= 0)
			return (error_msg("Error: invalid must_eat_count\n"));
	}
	else
		table->must_eat_count = -1;
	return (0);
}
