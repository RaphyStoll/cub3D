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
	fprintf(stderr, "\n");
	
#define PRINT_SIZE(ma_var) do { \
	printf("Taille : %zu KB\n", sizeof(ma_var) / 1024);\
} while (0)
/*	
#define ASSERT_EQ(expected, actual) do { \
    if ((expected) != (actual)) { \
        fprintf(stderr, \
            "   > FAIL: expected %ld, got %ld\n", \
            (long)(expected), (long)(actual)); \
    } \
} while (0)
 */