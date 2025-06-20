#include <time.h>

typedef struct s_test_counters {
	int total;
	int passed;
	int failed;
} t_test_counters;

#define RUN_SUBTEST(name, func, stats) do { \
    printf("----- %s -----\n", name); \
    (stats)->total++; \
    int result = func(stats); \
    if (!result) { \
        (stats)->failed++; \
    } else { \
        (stats)->passed++; \
    } \
    printf("result: %s\n\n", result ? "OK 🟢" : "KO 🔴"); \
} while (0)


	
#define ASSERT_EQ(expected, actual) do { \
	if ((expected) != (actual)) { \
		printf("   > FAIL: expected %ld, got %ld\n", (long)(expected), (long)(actual)); \
		return 0; \
	} \
} while (0)