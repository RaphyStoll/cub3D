#include "../ci.h"
#include <stdbool.h>
#include <stdio.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include "../../libs/winlib/window.h"
#include "../../libs/errorlib/exit_code.h"

static int	test_base_init(t_test_counters *stats)
{
	t_window *win;
	win = window_init();
	stats->total++;
	if (!win)
	{
		printf(" > FAIL: struc is not initialised\n");
		stats->failed++;
	}
	stats->passed++;
	stats->total++;
	if (!win->mlx_ptr)
	{
		printf(" > FAIL: win->mlx_ptr is not initialised\n");
		stats->failed++;
	}
	stats->passed++;
	stats->total++;
	if (!win->win_ptr)
	{
		printf(" > FAIL: win->win_ptr is not initialised\n");
		stats->failed++;
	}
	stats->passed++;
	stats->total++;
	if (win->title_size == TITLE_SIZE && win->title_size > 0)
	{
		printf(" > FAIL: win->title_size is not initialised or < 0\n");
		stats->failed++;
	}
	stats->passed++;
	stats->total++;
	if (!win->max_h && win->max_h > 0)
	{
		printf(" > FAIL: win->max_h is not initialised or < 0\n");
		stats->failed++;
	}
	stats->passed++;
	stats->total++;
	if (!win->max_w && win->max_w > 0)
	{
		printf(" > FAIL: win->max_w is not initialised or < 0\n");
		stats->failed++;
	}
	stats->passed++;
	return stats->failed;
}

// static bool	test_malloc_crash(t_test_counters *stats)
// {
// 	stats->total++;
// 	struct rlimit original, limit;
// 	if (getrlimit(RLIMIT_AS, &original) != 0)
// 	{
// 		perror("getrlimit");
// 		return false;
// 	}

// 	pid_t pid = fork();
// 	if (pid < 0)
// 	{
// 		perror("fork");
// 		return false;
// 	}
// 	else if (pid == 0)
// 	{
		
// 		limit.rlim_cur = 4; //? taille en octet de ce qu'on veut limiter
// 		limit.rlim_max = original.rlim_max;
// 		setrlimit(RLIMIT_AS, &limit);
// 		window_init();
// 		//! au cas ou win_init n'exit pas
// 		exit(1);
// 	}
// 	else
// 	{
// 		int status;
// 		waitpid(pid, &status, 0);

// 		if (WIFEXITED(status) && WEXITSTATUS(status) == WIN_ERROR)
// 		{
// 			printf("✔ window_init failed as expected (exit %d)\n", WIN_ERROR);
// 			return true;
// 		}
// 		else
// 		{
// 			fprintf(stderr, "✖ Unexpected exit code: %d\n", WEXITSTATUS(status));
// 			return false;
// 		}
// 	}
// }


// static bool test_malloc_crash(t_test_counters *stats)
// {

// 	t_window * win = window_init();
// 	printf("size of mlx_ptr %lu\n", sizeof(win->mlx_ptr));
// 	printf("size of win_ptr %lu\n", sizeof(win->win_ptr));
// 	printf("size of title_size %lu\n", sizeof(win->title_size));
// 	printf("size of max_w %lu\n", sizeof(win->max_w));
// 	printf("size of max_h %lu\n", sizeof(win->max_h));
// 	stats->failed++;
// 	stats->passed++;
// 	stats->total++;
// 	return true;
// }

int	main(void)
{
	t_test_counters stats = {0};

	//RUN_SUBTEST("malloc crash", test_malloc_crash, &stats);
	RUN_SUBTEST("base init test", test_base_init, &stats);

	PRINT_STATS
	return stats.failed;
}