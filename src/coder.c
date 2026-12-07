#include "codexion.h"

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

static int	take_dongle(t_coder *coder, t_dongle *dongle)
{
	t_sim	*sim;

	sim = coder->sim;
	pthread_mutex_lock(&dongle->mutex);
	while (dongle->is_taken && !sim_is_stopped(sim))
		pthread_cond_wait(&dongle->cond, &dongle->mutex);
	if (sim_is_stopped(sim))
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (1);
	}
	dongle->is_taken = 1;
	pthread_mutex_unlock(&dongle->mutex);
	print_status(coder, "has taken a dongle");
	return (0);
}

static void	release_dongle(t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->is_taken = 0;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}

static void	compile(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	order_dongles(coder, &first, &second);
	if (take_dongle(coder, first))
		return ;
	if (take_dongle(coder, second))
	{
		release_dongle(first);
		return ;
	}
	pthread_mutex_lock(&coder->state_mutex);
	coder->last_compile_start_ms = now_ms();
	pthread_mutex_unlock(&coder->state_mutex);
	print_status(coder, "is compiling");
	sleep_ms(coder->sim->params.time_to_compile, coder->sim);
	pthread_mutex_lock(&coder->state_mutex);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->state_mutex);
	release_dongle(first);
	release_dongle(second);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	t_sim	*sim;

	coder = (t_coder *)arg;
	sim = coder->sim;
	while (!sim_is_stopped(sim))
	{
		compile(coder);
		print_status(coder, "is debugging");
		sleep_ms(sim->params.time_to_debug, sim);
		print_status(coder, "is refactoring");
		sleep_ms(sim->params.time_to_refactor, sim);
	}
	return (NULL);
}