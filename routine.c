/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moelgham <moelgham@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 17:31:32 by moelgham          #+#    #+#             */
/*   Updated: 2025/08/01 16:34:59 by moelgham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_action(t_data *data, char *str, int id)
{
	unsigned long	time;
	int				is_dead;

	is_dead = (ft_strcmp("died", str) == 0);
	time = get_current_time(data->start_time);
	pthread_mutex_lock(&(data->print_mtx));
	pthread_mutex_lock(&(data->simulation_mtx));
	if (data->simulation_stopped && !is_dead)
	{
		pthread_mutex_unlock(&(data->simulation_mtx));
		pthread_mutex_unlock(&(data->print_mtx));
		return ;
	}
	pthread_mutex_unlock(&(data->simulation_mtx));
	printf("%lu %d %s\n", time, id, str);
	pthread_mutex_unlock(&(data->print_mtx));
}

void	take_forks(t_philo *philo, t_data *data)
{
	int	left_fork;
	int	right_fork;

	left_fork = philo->id - 1;
	right_fork = philo->id % data->philos_nbr;
	if (philo->id % 2 == 1)
	{
		pthread_mutex_lock(&(data->forks[left_fork]));
		print_action(data, "has taken left fork", philo->id);
		pthread_mutex_lock(&(data->forks[right_fork]));
		print_action(data, "has taken right fork", philo->id);
	}
	else
	{
		pthread_mutex_lock(&(data->forks[right_fork]));
		print_action(data, "has taken right fork", philo->id);
		pthread_mutex_lock(&(data->forks[left_fork]));
		print_action(data, "has taken left fork", philo->id);
	}
}

void	release_forks(t_philo *philo, t_data *data)
{
	pthread_mutex_t	*forks;

	forks = data->forks;
	pthread_mutex_unlock(&(forks[philo->id - 1]));
	pthread_mutex_unlock(&(forks[philo->id % data->philos_nbr]));
}

int	eat(t_philo *philo, t_data *data)
{
	take_forks(philo, data);
	print_action(data, "is eating", philo->id);
	pthread_mutex_lock(&(philo->last_time_eat_mtx));
	philo->last_time_eat = get_current_time(data->start_time);
	pthread_mutex_unlock(&(philo->last_time_eat_mtx));
	my_usleep(data, data->time_to_eat);
	release_forks(philo, data);
	return (1);
}

int	is_dead(t_philo *philo, t_data *data)
{
	unsigned long	current_time;
	unsigned long	time_since_last_meal;

	current_time = get_current_time(data->start_time);
	pthread_mutex_lock(&(philo->last_time_eat_mtx));
	time_since_last_meal = current_time - philo->last_time_eat;
	pthread_mutex_unlock(&(philo->last_time_eat_mtx));
	if (time_since_last_meal > data->time_to_die)
	{
		return (1);
	}
	return (0);
}
