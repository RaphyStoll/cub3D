/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ci.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 19:00:00 by blucken           #+#    #+#             */
/*   Updated: 2025/06/30 19:34:13 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CI_H
# define CI_H

# include <time.h>

typedef struct s_test_counters
{
	int	total;
	int	passed;
	int	failed;
} t_test_counters;

/*
** Les macros fonctions et ternaires sont interdites par la norme 42.
** Il faut remplacer RUN_SUBTEST, PRINT_STATS, ASSERT_EQ par des fonctions classiques dans un .c
*/

#endif