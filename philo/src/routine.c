/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+
	+:+     */
/*   By: dabuchhe <dabuchhe@student.42lyon.fr>      +#+  +:+
	+#+        */
/*                                                +#+#+#+#+#+
	+#+           */
/*   Created: 2025/09/12 19:28:18 by dabuchhe          #+#    #+#             */
/*   Updated: 2025/09/12 19:28:18 by dabuchhe         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	sync_philo(t_philo *philo)
{
	pthread_mutex_lock(&philo->mtx->start);
	philo->t_last_eat = philo->data->t_start;
	pthread_mutex_unlock(&philo->mtx->start);
	if (philo->id % 2 == 0)
	{
		lock_and_print(philo->id, "is thinking", philo->data);
		ft_usleep(philo->data->t_eat * 1000 / 2, philo);
	}
}

static void	*routine(void *args)
{
	t_philo	*philo;

	philo = (t_philo *)args;
	sync_philo(philo);
	while (1)
	{
		if (check_death(philo))
			return (NULL);
		eating(philo);
		if (check_death(philo))
			return (NULL);
		lock_and_print(philo->id, "is sleeping", philo->data);
		if (ft_usleep(philo->data->t_sleep * 1000, philo))
			return (NULL);
		lock_and_print(philo->id, "is thinking", philo->data);
		if (philo->data->t_die - philo->data->t_eat > philo->data->t_eat
			+ philo->data->t_sleep)
			ft_usleep(philo->data->t_eat * 1000, philo);
		usleep(50);
	}
	return (NULL);
}

int	launch_routine(t_data *data)
{
	int	i;

	i = 0;
	pthread_mutex_lock(&data->mtx.start);
	while (i < data->nb_philo)
	{
		if (w_pthread_create(&data->philo[i].thread, routine, &data->philo[i],
				data))
			return (1);
		usleep(50);
		i++;
	}
	data->t_start = get_time_ms();
	pthread_mutex_unlock(&data->mtx.start);
	return (0);
}
