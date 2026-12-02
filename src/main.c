#include "codexion.h"
#include <stdio.h>

int	main(int argc, char **argv)
{
	t_params	p;

	if (parse_args(argc, argv, &p) != 0)
		return (1);
	parse_args(argc, argv, &p);
	printf("coders: %d, burnout: %d, scheduler: %d\n",
		p.nb_coders, p.time_to_burnout, p.scheduler);
	return (0);
}