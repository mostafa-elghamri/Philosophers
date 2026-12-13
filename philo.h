/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moelgham <moelgham@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/05 15:57:03 by abouchfa          #+#    #+#             */
/*   Updated: 2025/08/01 16:11:06 by moelgham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <sys/time.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_data
{
	int				someone_died;
	pthread_mutex_t	simulation_mtx;
	int				simulation_stopped;
	int				must_eat_nbr;
	int				philos_nbr;
	int				total_philo_eat;
	unsigned long	start_time;
	unsigned long	time_to_die;
	unsigned long	time_to_eat;
	unsigned long	time_to_sleep;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mtx;
	pthread_mutex_t	total_eat_mtx;
}	t_data;

typedef struct s_philo
{
	pthread_mutex_t	sim_mtx;
	int				eat_count;
	int				id;
	unsigned long	last_time_eat;
	pthread_t		thread;
	t_data			*data;
	pthread_mutex_t	last_time_eat_mtx;
}	t_philo;

typedef struct s_resources
{
	t_philo			philos[200];
	pthread_mutex_t	forks[200];
}	t_resources;

/* --------------- Core Functions --------------- */
int				initialize(int ac, char **av, t_data *data, t_resources *res);
void			run_simulation(t_data *data, t_resources *res);

/* --------------- Time Functions --------------- */
unsigned long	get_current_time(unsigned long st_time);
int				my_usleep(t_data *data, unsigned long milliseconds);
int				set_data(int ac, char **av, t_data *data, t_resources *res);
void			init_data(int ac, char **av, t_data *data);

/* ------------------- Utils ------------------- */
int				validate_input(int ac, char **av);
long			ft_atoi(const char *str);
int				ft_strcmp(const char *s1, const char *s2);
void			ft_putstr_fd(char *s, int fd);

/* ----------------- Routine ------------------- */
int				eat(t_philo *philo, t_data *data);
int				is_dead(t_philo *philo, t_data *data);
void			print_action(t_data *data, char *str, int id);
void			*routine(void *arg);
void			run_philo_loop(t_philo *philo, t_data *data, int *eat_counter);

/* ---------------- Supervisor ---------------- */
int				supervisor(t_philo *philos, t_data *data);
int				check_philosopher_deaths(t_philo *philos, t_data *data);
int				check_meals_completion(t_data *data);
void			set_simulation_stopped(t_data *data);

/* ---------------- Forks Management ----------- */
void			take_forks(t_philo *philo, t_data *data);
void			release_forks(t_philo *philo, t_data *data);

#endif