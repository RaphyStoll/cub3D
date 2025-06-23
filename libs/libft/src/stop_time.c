/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stop_time.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 13:28:38 by blucken           #+#    #+#             */
/*   Updated: 2025/06/19 13:29:06 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <time.h>
#include <inttypes.h>
#include "ft_debug.h"
#include "libft.h"

// Définition des constantes manquantes
#define MAX_NUMBER_BREAKPOINTS 10
#define NUMBER_MUTED 5
static const int MUTED_BREAKPOINTS[NUMBER_MUTED] = {0, 1, 2, 3, 4};

void	stop_time(char *msg, int break_point, int reset_stop)
{
	static int		stop[MAX_NUMBER_BREAKPOINTS];
	int				delta;
	struct timespec	tms;
	int				i;

	if (reset_stop)
		stop[break_point] = 0;
	clock_gettime(CLOCK_REALTIME, &tms);
	delta = tms.tv_sec % 10 * 1000000 + tms.tv_nsec / 1000;
	i = 0;
	while (i < NUMBER_MUTED)
	{
		if (break_point == MUTED_BREAKPOINTS[i])
		{
			stop[break_point] = delta;
			return ;
		}
		i++;
	}
	if (stop[break_point] == 0)
		ft_dprintf(STDOUT_FILENO, "%i %s\n", (int) 0, msg); // Utilisation correcte de ft_dprintf
	else
		ft_dprintf(STDOUT_FILENO, "%i %s\n", delta - stop[break_point], msg);
	stop[break_point] = delta;
}
