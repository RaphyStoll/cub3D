/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_walls_mt.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 14:43:31 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 14:43:48 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <pthread.h>

void	*render_job_worker(void *arg)
{
	t_render_job	*job;
	t_data			*data;
	t_ray			ray;
	int				x;

	job = (t_render_job *)arg;
	data = job->data;
	(void)ft_memset(&ray, 0, sizeof(t_ray));
	x = job->x_start;
	while (x <= job->x_end)
	{
		render_column(data, &ray, x);
		x++;
	}
	return (NULL);
}

static int	mt_compute_chunk(int width)
{
	int	chunk;

	chunk = width / RENDER_THREADS * 2;
	if (chunk < 1)
		chunk = 1;
	return (chunk);
}

static void	mt_run_single(t_data *data, int width)
{
	t_render_job	job;

	job.data = data;
	job.x_start = 0;
	job.x_end = width - 1;
	render_job_worker(&job);
}

void	render_walls_mt(t_data *data)
{
	pthread_t		threads[RENDER_THREADS];
	t_render_job	jobs[RENDER_THREADS];
	bool			created[RENDER_THREADS];
	int				width;
	int				chunk;

	if (!data || data->img.width <= 0)
		return ;
	width = data->img.width;
	if (width < 64 || data->keys.k)
	{
		mt_run_single(data, width);
		return ;
	}
	chunk = mt_compute_chunk(width);
	mt_prepare(created, RENDER_THREADS);
	mt_dispatch((t_mt){data, threads, jobs, created, chunk, width});
	mt_join(threads, created);
}
