/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads_prepare.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 14:42:19 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 14:43:26 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <pthread.h>

void	mt_dispatch(t_mt m)
{
	int	i;
	int	start;
	int	end;
	int	res;

	i = 0;
	start = 0;
	while (start < m.width && i < RENDER_THREADS)
	{
		end = start + m.chunk - 1;
		if (i == RENDER_THREADS - 1 || end >= m.width - 1)
			end = m.width - 1;
		m.jobs[i].data = m.data;
		m.jobs[i].x_start = start;
		m.jobs[i].x_end = end;
		res = pthread_create(&m.threads[i], NULL,
				render_job_worker, &m.jobs[i]);
		if (res == 0)
			m.flags[i] = true;
		else
			render_job_worker(&m.jobs[i]);
		start = end + 1;
		i++;
	}
}

void	mt_join(pthread_t *threads, bool *flags)
{
	int	i;

	i = 0;
	while (i < RENDER_THREADS)
	{
		if (flags[i])
			pthread_join(threads[i], NULL);
		i++;
	}
}

void	mt_prepare(bool *flags, int count)
{
	int	k;

	k = 0;
	while (k < count)
	{
		flags[k] = false;
		k++;
	}
}
