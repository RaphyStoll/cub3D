/* ************************************************************************** */
/*                                                                            */
/*                           Test File - test: ft_strlen                      */
/*                                                                            */
/*   Created: 2025/05/11 21:48:28                                             */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include "../includes/ci.h"

size_t	ft_strlen(const char *str);

static int test_strlen_case(const char *input, const char *label, t_test_counters *stats)
{
	stats->total++;
	size_t expected = 1;
	size_t actual = ft_strlen(input);
	if (expected != actual)
	{
		printf(" > FAIL: [%s]: ft_strlen(\"%s\") = %zu (expected %zu)\n",
			label, input, actual, expected);

		fprintf(stderr, "ft_strlen: %s\n", label);
		stats->failed++;
		return false;
	}
	stats->passed++;
	return true;
}

static int test_empty_string(t_test_counters *stats)
{
	return test_strlen_case("", "empty", stats);
}
static int test_single_char(t_test_counters *stats)       
{
	return test_strlen_case("a", "single char", stats);
}

static int test_short_string(t_test_counters *stats)      
{
	return test_strlen_case("abc", "short string", stats);
}

static int test_hello_world(t_test_counters *stats)       
{
	return test_strlen_case("Hello World!", "Hello World!", stats);
}

static int test_spaces_only(t_test_counters *stats)       
{
	return test_strlen_case("   ", "spaces only", stats);
}

static int test_escaped_chars(t_test_counters *stats)     
{
	return test_strlen_case("\n\t\r", "escaped chars", stats);
}

static int test_long_text(t_test_counters *stats)         
{
	return test_strlen_case("Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua.", "long text", stats);
}

int main(void)
{
	t_test_counters stats = {0};

    RUN_SUBTEST("test_empty_string", test_empty_string, &stats);
    RUN_SUBTEST("test_single_char", test_single_char, &stats);
    RUN_SUBTEST("test_short_string", test_short_string, &stats);
    RUN_SUBTEST("test_hello_world", test_hello_world, &stats);
    RUN_SUBTEST("test_spaces_only", test_spaces_only, &stats);
    RUN_SUBTEST("test_escaped_chars", test_escaped_chars, &stats);
    RUN_SUBTEST("test_long_text", test_long_text, &stats);

    printf("===== Résumé =====\n");
    printf("✅ %d / %d tests réussis\n", stats.passed, stats.total);
    printf("❌ %d échec(s)\n", stats.failed);
    return stats.failed;
}