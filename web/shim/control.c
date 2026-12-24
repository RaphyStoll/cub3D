#include <emscripten.h>
#include <sys/time.h>
#include <time.h>
#include "mlx_web.h"

static int64_t	g_paused_at;
static int64_t	g_time_away;

static int64_t	real_time(void)
{
	struct timespec	now;

	clock_gettime(CLOCK_REALTIME, &now);
	return (now.tv_sec * 1000000LL + now.tv_nsec / 1000);
}

/* build.sh renames gettimeofday to this: the game's clock stops during a pause. */
int	web_gettimeofday(struct timeval *restrict tv, void *restrict zone)
{
	const int64_t	now = (g_paused_at ? g_paused_at : real_time()) - g_time_away;

	(void)zone;
	tv->tv_sec = now / 1000000;
	tv->tv_usec = now % 1000000;
	return (0);
}

EMSCRIPTEN_KEEPALIVE void	web_pause(int paused)
{
	if (!web_is_looping() || !!paused == !!g_paused_at)
		return ;
	if (paused)
	{
		web_release_keys();
		g_paused_at = real_time();
		emscripten_pause_main_loop();
	}
	else
	{
		g_time_away += real_time() - g_paused_at;
		g_paused_at = 0;
		emscripten_resume_main_loop();
	}
}

EMSCRIPTEN_KEEPALIVE void	web_stop(void)
{
	if (web_is_looping())
		emscripten_cancel_main_loop();
	emscripten_force_exit(0);
}
