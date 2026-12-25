#include <emscripten.h>
#include <sys/time.h>
#include <time.h>
#include "mlx_web.h"

static int64_t	g_paused_at;
static int64_t	g_real_start;
static int64_t	g_game_start;
static int		g_speed = 100;

static int64_t	real_time(void)
{
	struct timespec	now;

	clock_gettime(CLOCK_REALTIME, &now);
	return (now.tv_sec * 1000000LL + now.tv_nsec / 1000);
}

static int64_t	game_time(void)
{
	const int64_t	now = g_paused_at ? g_paused_at : real_time();

	return (g_game_start + (now - g_real_start) * g_speed / 100);
}

/* From here on, the game's clock runs on from where it was. */
static void	restart_clock(int64_t real_now)
{
	g_game_start = game_time();
	g_real_start = real_now;
}

/* build.sh renames gettimeofday to this: the clock stops with the game, and slows with it. */
int	web_gettimeofday(struct timeval *restrict tv, void *restrict zone)
{
	const int64_t	now = game_time();

	(void)zone;
	tv->tv_sec = now / 1000000;
	tv->tv_usec = now % 1000000;
	return (0);
}

bool	web_is_paused(void)
{
	return (g_paused_at != 0);
}

/* The loop goes on and skips its frames: paused by Emscripten, it can end the program. */
EMSCRIPTEN_KEEPALIVE void	web_pause(int paused)
{
	if (!web_is_looping() || !!paused == !!g_paused_at)
		return ;
	if (paused)
	{
		web_release_keys();
		g_paused_at = real_time();
	}
	else
	{
		restart_clock(real_time());
		g_paused_at = 0;
	}
	web_update_sound();
}

/* The frames follow the clock too: the whole game slows down, not only its timers. */
EMSCRIPTEN_KEEPALIVE void	web_speed(int percent)
{
	if (percent <= 0 || percent > 100)
		return ;
	restart_clock(g_paused_at ? g_paused_at : real_time());
	g_speed = percent;
}

EM_JS(void, js_secret_end, (void), {
	Module.onSecretEnd?.();
});

void	web_secret_end(void)
{
	js_secret_end();
}

EM_JS(void, js_won, (void), {
	Module.onWin?.();
});

void	web_won(void)
{
	js_won();
}

EMSCRIPTEN_KEEPALIVE void	web_stop(void)
{
	if (web_is_looping())
		emscripten_cancel_main_loop();
	web_close_sound();
	emscripten_force_exit(0);
}
