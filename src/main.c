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
	i = 0;
	while (i < sim.params.nb_coders)
	{
		pthread_join(sim.coders[i].thread, NULL);
		i++;
	}
	cleanup_sim(&sim);
	return (0);
}