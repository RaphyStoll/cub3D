/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:24:35 by blucken           #+#    #+#             */
/*   Updated: 2025/11/25 15:45:56 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static double	ennemy_distance_min(t_data *data);
static bool		prepare_blur_context(t_data *data, bool *initialized);
static bool		update_blur_filter_if_needed(t_data *data, t_img *filter);
void			adjust_blur_ennemy_distance(t_data *data);

void	apply_blur(t_data *data)
{
	static bool	initialized = false;
	t_img		*filter;

	filter = NULL;
	if (!data)
		return ;
	if (!data->img.addr || data->blur_radius >= 1.0)
		return ;
	if (!prepare_blur_context(data, &initialized))
		return ;
	if (!data->death.isdead)
		adjust_blur_ennemy_distance(data);
	if (!update_blur_filter_if_needed(data, filter))
		return ;
	if (data->blur_filter && data->blur_filter->addr)
		process_blur_simd(data, data->blur_filter);
}

void	adjust_blur_ennemy_distance(t_data *data)
{
	double	distance;
	double	gradient;
	double	previous;

	if (!data || data->death.isdead)
		return ;
	distance = ennemy_distance_min(data);
	if (distance < 0.1)
		distance = 0.1;
	gradient = 0.05 * distance + 1.5;
	if (gradient > 3.0)
		gradient = 3.0;
	else if (gradient < 1.50)
		gradient = 1.50;
	previous = data->blur_gradient;
	if (gradient < previous - 0.002 || gradient > previous + 0.002)
	{
		data->blur_gradient = gradient;
		data->blur_dirty = true;
	}
}

static double	ennemy_distance_min(t_data *data)
{
	int		i;
	double	distance;
	double	distance_min;
	double	dx;
	double	dy;

	distance_min = 15.0;
	i = 0;
	while (i < data->enemy_count)
	{
		dx = data->player.pos_x - data->enemies[i].pos_x;
		dy = data->player.pos_y - data->enemies[i].pos_y;
		distance = sqrt(dx * dx + dy * dy);
		if (i == 0)
			distance_min = distance;
		else if (distance < distance_min)
			distance_min = distance;
		i++;
	}
	return (distance_min);
}

static bool	prepare_blur_context(t_data *data, bool *initialized)
{
	if (!*initialized)
	{
		init_blur_params(data);
		init_blur_cache(data);
		*initialized = true;
	}
	if (!data->blur_lookup.sqrt_table)
	{
		init_blur_lookup(data);
		if (!data->blur_lookup.sqrt_table)
			return (false);
	}
	return (true);
}

static bool	update_blur_filter_if_needed(t_data *data, t_img *filter)
{
	if (!data->blur_dirty)
		return (data->blur_filter && data->blur_filter->addr);
	filter = NULL;
	if (data->blur_cache.enabled)
		filter = get_cached_filter(data, data->blur_radius,
				data->blur_gradient);
	if (!filter)
	{
		if (!data->blur_cache.enabled && data->blur_filter)
		{
			mlx_destroy_image(data->mlx, data->blur_filter->img);
			safe_free((void **)&data->blur_filter);
		}
		filter = create_blur_filter(data, data->blur_radius,
				data->blur_gradient);
		if (data->blur_cache.enabled && filter && filter->addr)
			cache_filter(data, data->blur_radius,
				data->blur_gradient, filter);
	}
	if (!filter || !filter->addr)
		return (false);
	data->blur_filter = filter;
	data->blur_dirty = false;
	return (true);
}
