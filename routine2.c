/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moelgham <moelgham@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 17:30:10 by moelgham          #+#    #+#             */
/*   Updated: 2025/08/01 16:54:27 by moelgham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	update_eat_counter(t_data *data, int *eat_counter)
{
	if (data->must_eat_nbr != -1 && *eat_counter >= data->must_eat_nbr)
	{
		pthread_mutex_lock(&data->total_eat_mtx);
		data->total_philo_eat++;
		pthread_mutex_unlock(&data->total_eat_mtx);
	}
}

void	run_philo_loop(t_philo *philo, t_data *data, int *eat_counter)
{
	int	should_stop;

	*eat_counter = 0;
	while (1)
	{
		pthread_mutex_lock(&data->simulation_mtx);
		should_stop = data->simulation_stopped;
		pthread_mutex_unlock(&data->simulation_mtx);
		if (should_stop)
			break ;
		eat(philo, data);
		(*eat_counter)++;
		update_eat_counter(data, eat_counter);
		if (data->must_eat_nbr != -1 && *eat_counter >= data->must_eat_nbr)
			break ;
		print_action(data, "is sleeping", philo->id);
		my_usleep(data, data->time_to_sleep);
		print_action(data, "is thinking", philo->id);
		if (data->time_to_eat > data->time_to_sleep)
			my_usleep(data, (data->time_to_eat - data->time_to_sleep));
		if (data->philos_nbr % 2 == 1)
			my_usleep(data, (data->time_to_eat / 2));
	}
}

void	*routine(void *arg)
{
	t_philo	*philo;
	t_data	*data;
	int		eat_counter;

	philo = (t_philo *)arg;
	data = philo->data;
	if (data->philos_nbr == 1)
	{
		print_action(data, "has taken left fork", philo->id);
		my_usleep(data, data->time_to_die);
		return (NULL);
	}
	if (philo->id % 2 == 1)
		my_usleep(data, (data->time_to_eat / 2));
	run_philo_loop(philo, data, &eat_counter);
	return (NULL);
}
