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

void take_fork(t_philo *philo, pthread_mutex_t *fork, bool *fork_used) 
{
	while (1) 
	{
		if (check_death(philo))
			return;
		pthread_mutex_lock(fork);
		if (*fork_used == false) 
		{
			*fork_used = true;
			pthread_mutex_unlock(fork);
			break; 
		}
		pthread_mutex_unlock(fork);
	}
	lock_and_print(philo->id, "has taken a fork", philo->data);
} 

void	drop_fork(pthread_mutex_t *fork, bool *fork_used)
{
	pthread_mutex_lock(fork);
	*fork_used = false;
	pthread_mutex_unlock(fork);
}

void	philo_eating_alone(t_philo *philo)
{
	take_fork(philo, philo->l_fork, &philo->l_fork_used);
	ft_usleep(philo->data->t_die * 1000, philo);
	drop_fork(philo->l_fork, &philo->l_fork_used);
}

void eating(t_philo *philo)
{
	if (philo->data->nb_philo == 1)
	{
		philo_eating_alone(philo);
		return;
	}
	if (philo->id % 2 == 0)
	{
		take_fork(philo, philo->r_fork, philo->r_fork_used);
		take_fork(philo, philo->l_fork, &philo->l_fork_used);
	}
	else
	{
		take_fork(philo, philo->l_fork, &philo->l_fork_used);
		take_fork(philo, philo->r_fork, philo->r_fork_used);
	}
	lock_and_print(philo->id, "is eating", philo->data);
	pthread_mutex_lock(&philo->mtx->eat);
	philo->t_last_eat = get_time_ms();
	philo->nb_meal++;
	if (philo->nb_meal >= philo->data->must_eat && philo->data->must_eat != -1) 
		philo->finish = true;
	pthread_mutex_unlock(&philo->mtx->eat);
	ft_usleep(philo->data->t_eat * 1000, philo);
	drop_fork(philo->l_fork, &philo->l_fork_used);
	drop_fork(philo->r_fork, philo->r_fork_used);
}



void *routine(void *args)
{
	t_philo *philo; philo = (t_philo *)args;
	pthread_mutex_lock(&philo->mtx->start);
	philo->t_last_eat = philo->data->t_start;
	pthread_mutex_unlock(&philo->mtx->start);
	if (philo->id % 2 == 0)
	{
		lock_and_print(philo->id, "is thinking", philo->data);
		ft_usleep(philo->data->t_eat / 2, philo);
	}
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
		if (philo->data->t_die - philo->data->t_eat > philo->data->t_eat + philo->data->t_sleep) 
			usleep(philo->data->t_eat * 1000);
		usleep(50);
	}
	return (NULL);
}

int	launch_routine(t_data *data)
{
	int i;

	i = 0;
	pthread_mutex_lock(&data->mtx.start);
	while (i < data->nb_philo)
	{
		if (w_pthread_create(&data->philo[i].thread, routine, &data->philo[i],
			data))
			return (1);
		i++;
	}
	data->t_start = get_time_ms();
	pthread_mutex_unlock(&data->mtx.start);
	return (0);
}
