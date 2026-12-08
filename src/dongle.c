/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkonop@learner.42.tech <jkonop@learner.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:41:56 by jkonop            #+#    #+#             */
/*   Updated: 2026/12/08 16:05:49 by jkonop@lear      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <sys/time.h>

static int	can_take(t_dongle *dongle, int id)
{
	return (dongle->queue.items[0].coder_id == id
		&& !dongle->is_taken
		&& now_ms() >= dongle->available_at_ms);
}

static void	wait_turn(t_dongle *dongle)
{
	struct timespec	deadline;
	long			target_ms;

	target_ms = now_ms() + 1;
	deadline.tv_sec = target_ms / 1000;
	deadline.tv_nsec = (target_ms % 1000) * 1000000;
	pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &deadline);
}

void	enqueue_request(t_dongle *dongle, t_request req)
{
	pthread_mutex_lock(&dongle->mutex);
	heap_push(&dongle->queue, req);
	pthread_mutex_unlock(&dongle->mutex);
}

int	take_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	while (!can_take(dongle, coder->id))
	{
		if (sim_is_stopped(coder->sim))
		{
			pthread_mutex_unlock(&dongle->mutex);
			return (1);
		}
		wait_turn(dongle);
	}
	heap_pop(&dongle->queue);
	dongle->is_taken = 1;
	pthread_mutex_unlock(&dongle->mutex);
	print_status(coder, "has taken a dongle");
	return (0);
}

void	release_dongle(t_dongle *dongle, long cooldown_ms)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->is_taken = 0;
	dongle->available_at_ms = now_ms() + cooldown_ms;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}
