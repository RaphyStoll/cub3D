/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:26:33 by blucken           #+#    #+#             */
/*   Updated: 2025/09/10 17:09:15 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

bool	need_filter_update(t_data *data, double radius, double gradient)
{
	if (!data->blur_filter)
		return (true);
	if (data->blur_radius != radius || data->blur_gradient != gradient)
		return (true);
	return (false);
}

void	update_blur_filter(t_data *data, double radius, double gradient)
{
	if (data->blur_filter)
	{
		mlx_destroy_image(data->mlx, data->blur_filter->img);
		safe_free((void **)&data->blur_filter);
	}
	data->blur_filter = create_blur_filter(data, radius, gradient);
	data->blur_radius = radius;
	data->blur_gradient = gradient;
}

void	cleanup_blur_filter(t_data *data)
{
	if (data && data->blur_filter)
	{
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
