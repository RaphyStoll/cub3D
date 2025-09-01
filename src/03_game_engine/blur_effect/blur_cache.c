/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_cache.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:35:49 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 18:35:51 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// static int	find_free_cache_entry(t_blur_cache *cache);
// static int	find_oldest_cache_entry(t_blur_cache *cache);
// static void	replace_cache_entry(t_data *data, t_cache_data c, t_img *filter);

// void	cache_filter(t_data *data, double radius,
// 		double gradient, t_img *filter)
// {
// 	int	index;

// 	if (!data->blur_cache.enabled || !filter)
// 		return ;
// 	index = find_free_cache_entry(&data->blur_cache);
// 	if (index == -1)
// 		index = find_oldest_cache_entry(&data->blur_cache);
// 	replace_cache_entry(data, (t_cache_data){index, radius, gradient}, filter);
// }

// static int	find_free_cache_entry(t_blur_cache *cache)
// {
// 	int	i;

// 	i = 0;
// 	while (i < BLUR_CACHE_SIZE)
// 	{
// 		if (!cache->entries[i].filter)
// 			return (i);
// 		i++;
// 	}
// 	return (-1);
// }

// static int	find_oldest_cache_entry(t_blur_cache *cache)
// {
// 	int	i;
// 	int	oldest_index;
// 	int	oldest_frame;

// 	oldest_index = 0;
// 	oldest_frame = cache->entries[0].last_used_frame;
// 	i = 1;
// 	while (i < BLUR_CACHE_SIZE)
// 	{
// 		if (cache->entries[i].last_used_frame < oldest_frame)
// 		{
// 			oldest_frame = cache->entries[i].last_used_frame;
// 			oldest_index = i;
// 		}
// 		i++;
// 	}
// 	return (oldest_index);
// }

// static void	replace_cache_entry(t_data *data, t_cache_data c, t_img *filter)
// {
// 	if (data->blur_cache.entries[c.index].filter)
// 	{
// 		mlx_destroy_image(data->mlx,
// 			data->blur_cache.entries[c.index].filter->img);
// 		free(data->blur_cache.entries[c.index].filter);
// 	}
// 	data->blur_cache.entries[c.index].radius = c.radius;
// 	data->blur_cache.entries[c.index].gradient = c.gradient;
// 	data->blur_cache.entries[c.index].filter = filter;
// 	data->blur_cache.entries[c.index].in_use = true;
// 	data->blur_cache.entries[c.index].last_used_frame
// 		= data->blur_cache.current_frame;
// }
