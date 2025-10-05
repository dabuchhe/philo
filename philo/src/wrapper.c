/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wrapper.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+
	+:+     */
/*   By: dabuchhe <dabuchhe@student.42lyon.fr>      +#+  +:+
	+#+        */
/*                                                +#+#+#+#+#+
	+#+           */
/*   Created: 2025/09/12 19:32:27 by dabuchhe          #+#    #+#             */
/*   Updated: 2025/09/12 19:32:27 by dabuchhe         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	w_pthread_create(pthread_t *thread, void *routine, void *args, t_data *data)
{
	int	err;

	err = pthread_create(thread, NULL, routine, args);
	if (err)
		lock_and_print_err("pthread_create", &data->mtx.print);
	return (err);
}

int	w_pthread_mutex_init(pthread_mutex_t *mutex)
{
	int	err;

	err = pthread_mutex_init(mutex, NULL);
	if (err)
		write(2, "Error : pthread_mutex_init failed !\n", 36);
	return (err);
}
