/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkonop@learner.42.tech <jkonop@learner.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:41:56 by jkonop            #+#    #+#             */
/*   Updated: 2026/12/08 16:04:27 by jkonop@lear      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>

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

typedef struct s_request
{
	int		coder_id;
	long	priority;
	long	ticket;
}	t_request;

typedef struct s_heap
{
	t_request	items[2];
	int			size;
}	t_heap;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				is_taken;
	long			available_at_ms;
	t_heap			queue;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	pthread_t		thread;
	pthread_mutex_t	state_mutex;
	long			last_compile_start_ms;
	int				compile_count;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	struct s_sim	*sim;
}	t_coder;

typedef struct s_sim
{
	t_params		params;
	long			start_time_ms;
	int				stop;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	print_mutex;
	long			next_ticket;
	pthread_mutex_t	ticket_mutex;
	t_dongle		*dongles;
	t_coder			*coders;
	pthread_t		monitor_thread;
}	t_sim;

int			parse_args(int argc, char **argv, t_params *p);
int			print_error(char *message);
long		now_ms(void);
void		sleep_ms(long duration_ms, t_sim *sim);
int			init_sim(t_sim *sim);
void		cleanup_sim(t_sim *sim);
int			sim_is_stopped(t_sim *sim);
void		set_stop(t_sim *sim);
void		print_status(t_coder *coder, char *message);
void		*coder_routine(void *arg);
void		*monitor_routine(void *arg);
void		heap_push(t_heap *heap, t_request req);
t_request	heap_pop(t_heap *heap);
void		enqueue_request(t_dongle *dongle, t_request req);
int			take_dongle(t_coder *coder, t_dongle *dongle);
void		release_dongle(t_dongle *dongle, long cooldown_ms);

#endif