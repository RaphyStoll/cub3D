/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_filter_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:15:26 by blucken           #+#    #+#             */
/*   Updated: 2025/11/24 16:11:12 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

void	init_blur_cache(t_data *data)
{
	int	i;

	data->blur_cache.current_frame = 0;
	data->blur_cache.enabled = (data->blur_cache.enabled && BLUR_CACHE);
	i = 0;
	while (i < BLUR_CACHE_SIZE)
	{
		data->blur_cache.entries[i].radius = -1.0;
		data->blur_cache.entries[i].gradient = -1.0;
		data->blur_cache.entries[i].filter = NULL;
		data->blur_cache.entries[i].in_use = false;
		data->blur_cache.entries[i].last_used_frame = 0;
		i++;
	}
}

void	cleanup_blur_cache(t_data *data)
{
	int	i;

	i = 0;
	while (i < BLUR_CACHE_SIZE)
	{
		if (data->blur_cache.entries[i].filter)
		{
			mlx_destroy_image(data->mlx,
				data->blur_cache.entries[i].filter->img);
			free(data->blur_cache.entries[i].filter);
			data->blur_cache.entries[i].filter = NULL;
		}
		i++;
	}
}

t_img	*get_cached_filter(t_data *data, double radius, double gradient)
{
	int		i;
	double	tolerance;

	if (!data->blur_cache.enabled)
		return (NULL);
	tolerance = 0.01;
	data->blur_cache.current_frame++;
	i = 0;
	while (i < BLUR_CACHE_SIZE)
	{
		if (data->blur_cache.entries[i].filter
			&& fabs(data->blur_cache.entries[i].radius - radius) < tolerance
			&& fabs(data->blur_cache.entries[i].gradient
				- gradient) < tolerance)
		{
			data->blur_cache.entries[i].last_used_frame
				= data->blur_cache.current_frame;
			return (data->blur_cache.entries[i].filter);
		}
		i++;
	}
	return (NULL);
}
