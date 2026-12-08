/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkonop@learner.42.tech <jkonop@learner.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:41:56 by jkonop            #+#    #+#             */
/*   Updated: 2026/12/08 16:05:20 by jkonop@lear      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdio.h>
#include <unistd.h>

static void	wake_everyone(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->params.nb_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
}

static void	announce_burnout(t_sim *sim, t_coder *coder)
{
	pthread_mutex_lock(&sim->print_mutex);
	set_stop(sim);
	printf("%ld %d burned out\n", now_ms() - sim->start_time_ms, coder->id);
	pthread_mutex_unlock(&sim->print_mutex);
	wake_everyone(sim);
}

static int	check_burnout(t_sim *sim)
{
	int		i;
	long	last_start_ms;

	i = 0;
	while (i < sim->params.nb_coders)
	{
		pthread_mutex_lock(&sim->coders[i].state_mutex);
		last_start_ms = sim->coders[i].last_compile_start_ms;
		pthread_mutex_unlock(&sim->coders[i].state_mutex);
		if (now_ms() - last_start_ms > sim->params.time_to_burnout)
		{
			announce_burnout(sim, &sim->coders[i]);
			return (1);
		}
		i++;
	}
	return (0);
}

static int	all_compiled_enough(t_sim *sim)
{
	int	i;
	int	count;

	i = 0;
	while (i < sim->params.nb_coders)
	{
		pthread_mutex_lock(&sim->coders[i].state_mutex);
		count = sim->coders[i].compile_count;
		pthread_mutex_unlock(&sim->coders[i].state_mutex);
		if (count < sim->params.nb_compiles_required)
			return (0);
		i++;
	}
	return (1);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;

	sim = (t_sim *)arg;
	while (1)
	{
		if (check_burnout(sim))
			return (NULL);
		if (all_compiled_enough(sim))
		{
			set_stop(sim);
			wake_everyone(sim);
			return (NULL);
		}
		usleep(500);
	}
}
