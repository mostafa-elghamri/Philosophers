/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moelgham <moelgham@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 17:30:49 by moelgham          #+#    #+#             */
/*   Updated: 2025/08/01 17:26:31 by moelgham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

unsigned long	get_current_time(unsigned long start_time)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) != 0)
	{
		perror("gettimeofday");
		return (0);
	}
	return (((tv.tv_sec * 1000UL) + (tv.tv_usec / 1000UL)) - start_time);
}

int	my_usleep(t_data *data, unsigned long milliseconds)
{
	unsigned long	start;
	unsigned long	elapsed;

	start = get_current_time(0);
	while (1)
	{
		pthread_mutex_lock(&data->simulation_mtx);
		if (data->simulation_stopped)
		{
			pthread_mutex_unlock(&data->simulation_mtx);
			return (1);
		}
		pthread_mutex_unlock(&data->simulation_mtx);
		elapsed = get_current_time(start);
		if (elapsed >= milliseconds)
			break ;
		usleep(500);
	}
	return (0);
}

void	init_data(int ac, char **av, t_data *data)
{
	data->start_time = get_current_time(0);
	data->philos_nbr = ft_atoi(av[1]);
	data->time_to_die = ft_atoi(av[2]);
	data->time_to_eat = ft_atoi(av[3]);
	data->time_to_sleep = ft_atoi(av[4]);
	data->must_eat_nbr = -1;
	data->total_philo_eat = 0;
	data->simulation_stopped = 0;
	if (ac == 6)
		data->must_eat_nbr = ft_atoi(av[5]);
	pthread_mutex_init(&data->print_mtx, NULL);
	pthread_mutex_init(&data->total_eat_mtx, NULL);
	pthread_mutex_init(&data->simulation_mtx, NULL);
}

int	set_data(int ac, char **av, t_data *data, t_resources *res)
{
	int	i;

	init_data(ac, av, data);
	data->forks = res->forks;
	i = -1;
	while (++i < data->philos_nbr)
	{
		res->philos[i].id = i + 1;
		res->philos[i].last_time_eat = get_current_time(data->start_time);
		res->philos[i].data = data;
		pthread_mutex_init(&res->philos[i].last_time_eat_mtx, NULL);
		pthread_mutex_init(&res->forks[i], NULL);
	}
	return (0);
}
