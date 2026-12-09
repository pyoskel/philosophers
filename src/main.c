/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pabartoc <pabartoc@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 11:14:53 by pabartoc          #+#    #+#             */
/*   Updated: 2026/12/09 09:45:40 by pabartoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	(void)av;
	t_table	table;

	if (ac != 5 && ac != 6)
	{
		write(2, "Error: wrong number of arguments\n", 33);
		return (1);
	}
	return (0);
}
