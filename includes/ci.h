#include <time.h>

typedef struct s_test_counters {
	int total;
	int passed;
	int failed;
} t_test_counters;

#define RUN_SUBTEST(name, func, stats) do { \
    printf("----- %s -----\n", name); \
    int result = func(stats); \
    printf("result: %s\n\n", result ? "OK 🟢" : "KO 🔴"); \
} while (0)

#define PRINT_STATS  \
	printf("===== Résumé =====\n"); \
    printf("✅ %d / %d tests réussis\n", stats.passed, stats.total); \
    printf("❌ %d échec(s)\n", stats.failed); \
	fprintf(stderr, "\n"); \
	fprintf(stderr, "✅ **%d / %d tests réussis\n**", stats.passed, stats.total); \
    fprintf(stderr, "❌ **%d échec(s)\n**", stats.total - stats.passed);
	
#define ASSERT_EQ(expected, actual) do { \
	if ((expected) != (actual)) { \
		printf("   > FAIL: expected %ld, got %ld\n", (long)(expected), (long)(actual)); \
		return 0; \
	} \
} while (0)