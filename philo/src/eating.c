/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eating.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabuchhe <dabuchhe@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 16:02:51 by dabuchhe          #+#    #+#             */
/*   Updated: 2025/10/05 18:21:53 by dabuchhe         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	take_fork(t_philo *philo, pthread_mutex_t *fork, bool *fork_used)
{
	while (1)
	{
		if (check_death(philo))
			return ;
		pthread_mutex_lock(fork);
		if (*fork_used == false)
		{
			*fork_used = true;
			pthread_mutex_unlock(fork);
			break ;
		}
		pthread_mutex_unlock(fork);
		usleep(50);
	}
	lock_and_print(philo->id, "has taken a fork", philo->data);
}

static void	drop_fork(pthread_mutex_t *fork, bool *fork_used)
{
	pthread_mutex_lock(fork);
	*fork_used = false;
	pthread_mutex_unlock(fork);
}

static void	philo_eating_alone(t_philo *philo)
{
	pthread_mutex_lock(philo->l_fork);
	philo->l_fork_used = true;
	pthread_mutex_unlock(philo->l_fork);
	lock_and_print(philo->id, "has taken a fork", philo->data);
	ft_usleep(philo->data->t_die * 1000, philo);
	pthread_mutex_lock(philo->l_fork);
	philo->l_fork_used = false;
	pthread_mutex_unlock(philo->l_fork);
}

void	eating(t_philo *philo)
{
	if (philo->data->nb_philo == 1)
	{
		philo_eating_alone(philo);
		return ;
	}
	else if (philo->id % 2 == 0)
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
	philo->nb_meal++;
	if (philo->nb_meal >= philo->data->must_eat && philo->data->must_eat != -1)
		philo->finish = true;
	philo->t_last_eat = get_time_ms();
	pthread_mutex_unlock(&philo->mtx->eat);
	ft_usleep(philo->data->t_eat * 1000, philo);
	drop_fork(philo->l_fork, &philo->l_fork_used);
	drop_fork(philo->r_fork, philo->r_fork_used);
}
