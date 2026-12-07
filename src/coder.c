#include "codexion.h"

static void	take_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	while (dongle->is_taken)
		pthread_cond_wait(&dongle->cond, &dongle->mutex);
	dongle->is_taken = 1;
	pthread_mutex_unlock(&dongle->mutex);
	print_status(coder, "has taken a dongle");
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

	first = coder->left_dongle;
	second = coder->right_dongle;
	if (second < first)
	{
		first = coder->right_dongle;
		second = coder->left_dongle;
	}
	take_dongle(coder, first);
	take_dongle(coder, second);
	pthread_mutex_lock(&coder->state_mutex);
	coder->last_compile_start_ms = now_ms();
	pthread_mutex_unlock(&coder->state_mutex);
	print_status(coder, "is compiling");
	sleep_ms(coder->sim->params.time_to_compile);
	pthread_mutex_lock(&coder->state_mutex);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->state_mutex);
	release_dongle(first);
	release_dongle(second);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	int		done;

	coder = (t_coder *)arg;
	done = 0;
	while (done < coder->sim->params.nb_compiles_required)
	{
		compile(coder);
		print_status(coder, "is debugging");
		sleep_ms(coder->sim->params.time_to_debug);
		print_status(coder, "is refactoring");
		sleep_ms(coder->sim->params.time_to_refactor);
		done++;
	}
	return (NULL);
}