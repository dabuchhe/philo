/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabuchhe <dabuchhe@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 20:16:07 by dabuchhe          #+#    #+#             */
/*   Updated: 2025/10/05 13:25:17 by dabuchhe         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdlib.h>

static int	init_mutex(t_data *data)
{
	int	i;

	if (pthread_mutex_init(&data->mtx.eat, NULL))
		return (1);
	if (pthread_mutex_init(&data->mtx.print, NULL))
		return (1);
	if (pthread_mutex_init(&data->mtx.start, NULL))
		return (1);
	if (pthread_mutex_init(&data->mtx.death, NULL))
		return (1);
	data->forks = malloc(sizeof(t_fork) * data->nb_philo);
	if (!data->forks)
		return (1);
	i = 0;
	while (i < data->nb_philo)
	{
		if (pthread_mutex_init(&data->forks[i].mutex, NULL))
			return (1);
		data->forks[i].used = false;
		i++;
	}
	return (0);
}

static int	init_philo(t_data *data)
{
	int	i;

	data->philo = malloc(sizeof(t_philo) * data->nb_philo);
	if (!data->philo)
		return (1);
	i = 0;
	while (i < data->nb_philo)
	{
		data->philo[i].id = i;
		data->philo[i].nb_meal = 0;
		data->philo[i].finish = false;
		data->philo[i].data = data;
		data->philo[i].mtx = &data->mtx;
		data->philo[i].l_fork = &data->forks[i];
		data->philo[i].r_fork = &data->forks[(i + 1) % data->nb_philo];
		data->philo[i].t_last_eat = 0;
		i++;
	}
	return (0);
}

static int	init_data(char **av, t_data *data)
{
	data->nb_philo = atoi_secure(av[1]);
	if (data->nb_philo <= 0)
		return (1);
	data->t_die = atoi_secure(av[2]);
	data->t_eat = atoi_secure(av[3]);
	data->t_sleep = atoi_secure(av[4]);
	if (av[5])
		data->must_eat = atoi_secure(av[5]);
	else
		data->must_eat = -1;
	data->philo_died = false;
	data->end_simu = false;
	return (0);
}

int	init_all(char **av, t_data *data)
{
	if (init_data(av, data))
		return (1);
	if (init_philo(data))
		return (1);
	if (init_mutex(data))
		return (1);
	return (0);
}