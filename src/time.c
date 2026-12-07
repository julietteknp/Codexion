#include "codexion.h"
#include <sys/time.h>
#include <unistd.h>

long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	sleep_ms(long duration_ms, t_sim *sim)
{
	long	target_ms;

	target_ms = now_ms() + duration_ms;
	while (now_ms() < target_ms && !sim_is_stopped(sim))
		usleep(500);
}