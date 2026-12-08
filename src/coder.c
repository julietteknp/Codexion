/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkonop@learner.42.tech <jkonop@learner.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:41:56 by jkonop            #+#    #+#             */
/*   Updated: 2026/12/08 16:05:36 by jkonop@lear      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>

static void	order_dongles(t_coder *coder, t_dongle **first, t_dongle **second)
{
	*first = coder->left_dongle;
	*second = coder->right_dongle;
	if (*second < *first)
	{
		*first = coder->right_dongle;
		*second = coder->left_dongle;
	}
}

static t_request	make_request(t_coder *coder)
{
	t_request	req;
	t_sim		*sim;

	sim = coder->sim;
	req.coder_id = coder->id;
	pthread_mutex_lock(&sim->ticket_mutex);
	req.ticket = sim->next_ticket;
	sim->next_ticket++;
	pthread_mutex_unlock(&sim->ticket_mutex);
	req.priority = req.ticket;
	if (sim->params.scheduler == EDF)
	{
		pthread_mutex_lock(&coder->state_mutex);
		req.priority = coder->last_compile_start_ms
			+ sim->params.time_to_burnout;
		pthread_mutex_unlock(&coder->state_mutex);
	}
	return (req);
}

static void	lonely_coder(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->is_taken = 1;
	pthread_mutex_unlock(&dongle->mutex);
	print_status(coder, "has taken a dongle");
	while (!sim_is_stopped(coder->sim))
		usleep(500);
}

static void	compile(t_coder *coder, t_dongle *first, t_dongle *second)
{
	t_sim		*sim;
	t_request	req;

	sim = coder->sim;
	req = make_request(coder);
	enqueue_request(first, req);
	enqueue_request(second, req);
	if (take_dongle(coder, first))
		return ;
	if (take_dongle(coder, second))
	{
		release_dongle(first, sim->params.dongle_cooldown);
		return ;
	}
	pthread_mutex_lock(&coder->state_mutex);
	coder->last_compile_start_ms = now_ms();
	pthread_mutex_unlock(&coder->state_mutex);
	print_status(coder, "is compiling");
	sleep_ms(sim->params.time_to_compile, sim);
	pthread_mutex_lock(&coder->state_mutex);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->state_mutex);
	release_dongle(first, sim->params.dongle_cooldown);
	release_dongle(second, sim->params.dongle_cooldown);
}

void	*coder_routine(void *arg)
{
	t_coder		*coder;
	t_sim		*sim;
	t_dongle	*first;
	t_dongle	*second;

	coder = (t_coder *)arg;
	sim = coder->sim;
	order_dongles(coder, &first, &second);
	if (first == second)
		lonely_coder(coder, first);
	if (coder->id % 2 == 0)
		sleep_ms(sim->params.time_to_compile / 2, sim);
	while (!sim_is_stopped(sim))
	{
		compile(coder, first, second);
		print_status(coder, "is debugging");
		sleep_ms(sim->params.time_to_debug, sim);
		print_status(coder, "is refactoring");
		sleep_ms(sim->params.time_to_refactor, sim);
	}
	return (NULL);
}
