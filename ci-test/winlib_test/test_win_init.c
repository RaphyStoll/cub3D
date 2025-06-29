#include "../includes/ci.h"
#include <stdbool.h>
#include <stdio.h>

static int	test_base_init(t_test_counters stats)
{
}

int	main(void)
{
	t_test_counters stats = {0};
	RUN_SUBTEST("base_init_test", test_base_init, &stats);
}