#ifndef CODEXION_H
# define CODEXION_H

# define FIFO 0
# define EDF 1

typedef struct s_params
{
	int	nb_coders;
	int	time_to_burnout;
	int	time_to_compile;
	int	time_to_debug;
	int	time_to_refactor;
	int	nb_compiles_required;
	int	dongle_cooldown;
	int	scheduler;
}	t_params;

int	parse_args(int argc, char **argv, t_params *p);

#endif