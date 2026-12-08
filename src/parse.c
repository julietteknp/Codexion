/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkonop@learner.42.tech <jkonop@learner.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:41:56 by jkonop            #+#    #+#             */
/*   Updated: 2026/12/08 16:05:28 by jkonop@lear      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>

int	print_error(char *message)
{
	fprintf(stderr, "Error: %s\n", message);
	return (1);
}

int	parse_int(char *str, int *out)
{
	long	number;

	if (*str == '\0')
		return (1);
	number = 0;
	while (*str)
	{
		if (*str < '0' || *str > '9')
			return (1);
		number = number * 10 + (*str - '0');
		if (number > INT_MAX)
			return (1);
		str++;
	}
	*out = (int)number;
	return (0);
}

int	parse_args(int argc, char **argv, t_params *p)
{
	if (argc != 9)
		return (print_error("expected 8 arguments"));
	if (parse_int(argv[1], &p->nb_coders)
		|| parse_int(argv[2], &p->time_to_burnout)
		|| parse_int(argv[3], &p->time_to_compile)
		|| parse_int(argv[4], &p->time_to_debug)
		|| parse_int(argv[5], &p->time_to_refactor)
		|| parse_int(argv[6], &p->nb_compiles_required)
		|| parse_int(argv[7], &p->dongle_cooldown))
		return (print_error("arguments must be non-negative integers"));
	if (p->nb_coders < 1)
		return (print_error("at least one coder is required"));
	if (strcmp(argv[8], "fifo") == 0)
		p->scheduler = FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		p->scheduler = EDF;
	else
		return (print_error("scheduler must be fifo or edf"));
	return (0);
}
