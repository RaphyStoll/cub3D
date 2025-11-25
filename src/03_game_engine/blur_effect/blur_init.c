/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:26:33 by blucken           #+#    #+#             */
/*   Updated: 2025/11/25 14:56:17 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	reset_cache_entry(t_blur_cache_entry *entry);
static void	clear_filter_from_cache(t_data *data);

void	init_blur_params(t_data *data)
{
	if (!data)
		return ;
	data->blur_radius = -0.10;
	data->blur_gradient = 3.00;
	data->blur_filter = NULL;
	data->blur_dirty = true;
	data->blur_cache.enabled = BLUR_CACHE;
}

void	cleanup_blur_filter(t_data *data)
{
	if (!data)
		return ;
	if (data->blur_filter)
	{
		if (data->blur_cache.enabled)
			clear_filter_from_cache(data);
		mlx_destroy_image(data->mlx, data->blur_filter->img);
		safe_free((void **)&data->blur_filter);
		data->blur_filter = NULL;
	}
	cleanup_blur_lookup(data);
	cleanup_blur_cache(data);
}

void	set_blur_params(t_data *data, double radius, double gradient)
{
	if (!data)
		return ;
	if (data->blur_radius != radius || data->blur_gradient != gradient)
	{
		data->blur_radius = radius;
		data->blur_gradient = gradient;
		data->blur_dirty = true;
	}
}

static void	reset_cache_entry(t_blur_cache_entry *entry)
{
	entry->filter = NULL;
	entry->in_use = false;
	entry->radius = -1.0;
	entry->gradient = -1.0;
}

static void	clear_filter_from_cache(t_data *data)
{
	int	index;

	index = 0;
	while (index < BLUR_CACHE_SIZE)
	{
		if (data->blur_cache.entries[index].filter == data->blur_filter)
			reset_cache_entry(&data->blur_cache.entries[index]);
		index++;
	}
}
