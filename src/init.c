/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkonop@learner.42.tech <jkonop@learner.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:41:56 by jkonop            #+#    #+#             */
/*   Updated: 2026/12/08 16:06:18 by jkonop@lear      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>

static void	init_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->params.nb_coders)
	{
		pthread_mutex_init(&sim->dongles[i].mutex, NULL);
		pthread_cond_init(&sim->dongles[i].cond, NULL);
		sim->dongles[i].is_taken = 0;
		sim->dongles[i].available_at_ms = 0;
		sim->dongles[i].queue.size = 0;
		i++;
	}
}

static void	init_coders(t_sim *sim)
{
	int	i;
	int	n;

	n = sim->params.nb_coders;
	i = 0;
	while (i < n)
	{
		sim->coders[i].id = i + 1;
		pthread_mutex_init(&sim->coders[i].state_mutex, NULL);
		sim->coders[i].last_compile_start_ms = 0;
		sim->coders[i].compile_count = 0;
		sim->coders[i].left_dongle = &sim->dongles[i];
		sim->coders[i].right_dongle = &sim->dongles[(i + 1) % n];
		sim->coders[i].sim = sim;
		i++;
	}
}

int	init_sim(t_sim *sim)
{
	sim->stop = 0;
	sim->next_ticket = 0;
	sim->dongles = malloc(sizeof(t_dongle) * sim->params.nb_coders);
	sim->coders = malloc(sizeof(t_coder) * sim->params.nb_coders);
	if (!sim->dongles || !sim->coders)
	{
		free(sim->dongles);
		free(sim->coders);
		return (1);
	}
	pthread_mutex_init(&sim->stop_mutex, NULL);
	pthread_mutex_init(&sim->print_mutex, NULL);
	pthread_mutex_init(&sim->ticket_mutex, NULL);
	init_dongles(sim);
	init_coders(sim);
	return (0);
}
