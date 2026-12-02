#include "codexion.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>

int	erreur(char *message)
{
	fprintf(stderr, "Error: %s\n", message);
	return (1);
}

int parse_int(char *str, int *out)
{
    long    nombre;
    char    *p;

    p = str;

    if (*p == '\0')
        return (1);

    nombre = 0;
    while (*p)
    {
        if (*p < '0' || *p > '9')
            return (1);
        nombre = nombre * 10 + (*p - '0');
        if (nombre > INT_MAX)
            return (1);
        p++;
    }
    *out = (int)nombre;
    return (0);
}

int	parse_args(int argc, char **argv, t_params *p)
{
	if (argc != 9)
		return (erreur("expected 8 arguments"));
	if (parse_int(argv[1], &p->nb_coders)
		|| parse_int(argv[2], &p->time_to_burnout)
		|| parse_int(argv[3], &p->time_to_compile)
		|| parse_int(argv[4], &p->time_to_debug)
		|| parse_int(argv[5], &p->time_to_refactor)
		|| parse_int(argv[6], &p->nb_compiles_required)
		|| parse_int(argv[7], &p->dongle_cooldown))
		return (erreur("arguments must be non-negative integers"));
	if (p->nb_coders < 1)
		return (erreur("at least one coder is required"));
	if (strcmp(argv[8], "fifo") == 0)
		p->scheduler = FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		p->scheduler = EDF;
	else
		return (erreur("scheduler must be fifo or edf"));
	return (0);
}