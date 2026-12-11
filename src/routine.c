/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pabartoc <pabartoc@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 17:49:00 by pabartoc          #+#    #+#             */
/*   Updated: 2026/12/11 18:49:21 by pabartoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_status(t_philo *philo, const char *status)
{
	long	timestamp;

	pthread_mutex_lock(&philo->table->write_lock);
	if (!is_sim_stopped(philo->table))
	{
		timestamp = get_time_in_ms() - philo->table->start_time;
		printf("%ld %d %s\n", timestamp, philo->id, status);
	}
	pthread_mutex_unlock(&philo->table->write_lock);
}

static void	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->right_fork);
		print_status(philo, "has taken a fork");
		pthread_mutex_lock(philo->left_fork);
		print_status(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		print_status(philo, "has taken a fork");
		pthread_mutex_lock(philo->right_fork);
		print_status(philo, "has taken a fork");
	}
}

static void	eat_meal(t_philo *philo)
{
	take_forks(philo);
	pthread_mutex_lock(&philo->table->data_lock);
	philo->last_meal_time = get_time_in_ms();
	pthread_mutex_unlock(&philo->table->data_lock);
	print_status(philo, "is eating");
	precise_usleep(philo->table->time_to_eat, philo->table);
	pthread_mutex_lock(&philo->table->data_lock);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->table->data_lock);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

static void	*single_philo(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_status(philo, "has taken a fork");
	precise_usleep(philo->table->time_to_die, philo->table);
	pthread_mutex_unlock(philo->left_fork);
	return (NULL);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;
	long	think;

	philo = (t_philo *)arg;
	if (philo->table->num_philos == 1)
		return (single_philo(philo));
	if (philo->id % 2 == 0)
		usleep(1000);
	think = (philo->table->time_to_eat * 2) - philo->table->time_to_sleep;
	while (!is_sim_stopped(philo->table))
	{
		eat_meal(philo);
		if (is_sim_stopped(philo->table))
			break ;
		print_status(philo, "is sleeping");
		precise_usleep(philo->table->time_to_sleep, philo->table);
		if (is_sim_stopped(philo->table))
			break ;
		print_status(philo, "is thinking");
		if (philo->table->num_philos % 2 != 0 && think > 0)
			precise_usleep(think / 2, philo->table);
	}
	return (NULL);
}
