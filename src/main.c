/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkonop@learner.42.tech <jkonop@learner.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:41:56 by jkonop            #+#    #+#             */
/*   Updated: 2026/12/08 16:06:01 by jkonop@lear      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_sim	sim;
	int		i;

	if (parse_args(argc, argv, &sim.params) != 0)
		return (1);
	if (init_sim(&sim) != 0)
		return (print_error("memory allocation failed"));
	sim.start_time_ms = now_ms();
	i = 0;
	while (i < sim.params.nb_coders)
	{
		sim.coders[i].last_compile_start_ms = sim.start_time_ms;
		pthread_create(&sim.coders[i].thread, NULL, coder_routine,
			&sim.coders[i]);
		i++;
	}
	pthread_create(&sim.monitor_thread, NULL, monitor_routine, &sim);
	i = 0;
	while (i < sim.params.nb_coders)
	{
		pthread_join(sim.coders[i].thread, NULL);
		i++;
	}
	pthread_join(sim.monitor_thread, NULL);
	cleanup_sim(&sim);
	return (0);
}
