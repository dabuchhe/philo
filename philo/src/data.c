/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+
	+:+     */
/*   By: dabuchhe <dabuchhe@student.42lyon.fr>      +#+  +:+
	+#+        */
/*                                                +#+#+#+#+#+
	+#+           */
/*   Created: 2025/09/06 20:05:50 by dabuchhe          #+#    #+#             */
/*   Updated: 2025/09/06 20:05:50 by dabuchhe         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <pthread.h>
#include <unistd.h>

static int	init_mutex(t_data *data)
{
	int	i;

	if (w_pthread_mutex_init(&data->mtx.print))
		return (1);
	if (w_pthread_mutex_init(&data->mtx.death))
		return (1);
	if (w_pthread_mutex_init(&data->mtx.start))
		return (1);
	if (w_pthread_mutex_init(&data->mtx.eat))
		return (1);
	data->mtx.fork = malloc(sizeof(pthread_mutex_t) * data->nb_philo);
	if (!data->mtx.fork)
	{
		lock_and_print_err("malloc", &data->mtx.print);
		return (1);
	}
	i = 0;
	while (i < data->nb_philo)
	{
		if (pthread_mutex_init(&data->mtx.fork[i], NULL))
			return (1);
		i++;
	}
	return (0);
}

static int	init_philo(t_data *data)
{
	int	i;

	data->philo = malloc(sizeof(t_philo) * data->nb_philo);
	if (!data->philo)
	{
		lock_and_print_err("malloc", &data->mtx.print);
		return (1);
	}
	i = 0;
	while (i < data->nb_philo)
	{
		data->philo[i].id = i;
		data->philo[i].nb_meal = 0;
		data->philo[i].finish = false;
		data->philo[i].data = data;
		data->philo[i].mtx = &data->mtx;
		data->philo[i].l_fork = &data->mtx.fork[i];
		data->philo[i].r_fork = &data->mtx.fork[(i + 1) % data->nb_philo];
		data->philo[i].l_fork_used = false;
		data->philo[i].r_fork_used = &data->philo[(i + 1)
			% data->nb_philo].l_fork_used;
		i++;
	}
	return (0);
}

static int	init_data(char **av, t_data *data)
{
	data->nb_philo = atoi_secure(av[1]);
	if (data->nb_philo <= 0 || data->nb_philo > 250)
	{
		write(2, "Error: Bad arguments\n", 21);
		return (1);
	}
	data->t_die = atoi_secure(av[2]);
	data->t_eat = atoi_secure(av[3]);
	data->t_sleep = atoi_secure(av[4]);
	if (av[5])
	{
		data->must_eat = atoi_secure(av[5]);
		if (data->must_eat <= 0)
			return (1);
	}
	else
		data->must_eat = -1;
	data->philo_died = false;
	data->end_simu = false;
	data->t_start = 0;
	return (0);
}

int	init_all(char **av, t_data *data)
{
	if (init_data(av, data))
		return (1);
	if (init_mutex(data))
		return (1);
	if (init_philo(data))
		return (1);
	return (0);
}
