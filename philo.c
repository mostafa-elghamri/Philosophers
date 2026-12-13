/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moelgham <moelgham@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 15:29:35 by moelgham          #+#    #+#             */
/*   Updated: 2025/07/29 13:24:02 by moelgham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	initialize(int ac, char **av, t_data *data, t_resources *res)
{
	if (ac != 5 && ac != 6)
	{
		if (ac < 5)
			ft_putstr_fd("Error: Too few arguments!\n", 2);
		else
			ft_putstr_fd("Error: Too many arguments!\n", 2);
		return (1);
	}
	if (validate_input(ac, av))
		return (1);
	if (set_data(ac, av, data, res))
		return (1);
	return (0);
}

void	run_simulation(t_data *data, t_resources *res)
{
	int	i;

	i = -1;
	while (++i < data->philos_nbr)
		pthread_create(&res->philos[i].thread, NULL, routine, &res->philos[i]);
	supervisor(res->philos, data);
	i = -1;
	while (++i < data->philos_nbr)
		pthread_join(res->philos[i].thread, NULL);
	i = -1;
	while (++i < data->philos_nbr)
	{
		pthread_mutex_destroy(&res->philos[i].last_time_eat_mtx);
		pthread_mutex_destroy(&res->forks[i]);
	}
}

int	main(int ac, char **av)
{
	t_data		data;
	t_resources	res;

	if (initialize(ac, av, &data, &res))
		return (1);
	run_simulation(&data, &res);
	return (0);
}
