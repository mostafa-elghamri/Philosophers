/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   supervisor.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moelgham <moelgham@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 17:29:46 by moelgham          #+#    #+#             */
/*   Updated: 2025/08/01 16:55:06 by moelgham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	set_simulation_stopped(t_data *data)
{
	pthread_mutex_lock(&data->simulation_mtx);
	data->simulation_stopped = 1;
	pthread_mutex_unlock(&data->simulation_mtx);
}

int	check_philosopher_deaths(t_philo *philos, t_data *data)
{
	int	i;

	i = -1;
	while (++i < data->philos_nbr)
	{
		if (is_dead(&philos[i], data))
		{
			set_simulation_stopped(data);
			print_action(data, "died", philos[i].id);
			return (1);
		}
	}
	return (0);
}

int	check_meals_completion(t_data *data)
{
	int	all_ate;

	if (data->must_eat_nbr == -1)
		return (0);
	pthread_mutex_lock(&data->total_eat_mtx);
	all_ate = (data->total_philo_eat >= data->philos_nbr);
	pthread_mutex_unlock(&data->total_eat_mtx);
	if (all_ate)
	{
		set_simulation_stopped(data);
		return (1);
	}
	return (0);
}

int	supervisor(t_philo *philos, t_data *data)
{
	while (1)
	{
		if (check_philosopher_deaths(philos, data))
			return (1);
		if (check_meals_completion(data))
			return (0);
		usleep(100);
	}
}
