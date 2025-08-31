/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_walls_mt.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 13:43:51 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 13:44:03 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <pthread.h>

static void	*render_job_worker(void *arg)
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

static void	mt_prepare(bool *flags, int count)
{
	int	k;

	k = 0;
	while (k < count)
	{
		flags[k] = false;
		k++;
	}
}

static void	mt_dispatch(t_data *data, pthread_t *threads,
		t_render_job *jobs, bool *flags, int chunk, int width)
{
	int	i;
	int	start;
	int	end;
	int	res;

	i = 0;
	start = 0;
	while (start < width && i < RENDER_THREADS)
	{
		end = start + chunk - 1;
		if (i == RENDER_THREADS - 1 || end >= width - 1)
			end = width - 1;
		jobs[i].data = data;
		jobs[i].x_start = start;
		jobs[i].x_end = end;
		res = pthread_create(&threads[i], NULL, render_job_worker, &jobs[i]);
		if (res == 0)
			flags[i] = true;
		else
			render_job_worker(&jobs[i]);
		start = end + 1;
		i++;
	}
}

static void	mt_join(pthread_t *threads, bool *flags)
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
	mt_dispatch(data, threads, jobs, created, chunk, width);
	mt_join(threads, created);
}
