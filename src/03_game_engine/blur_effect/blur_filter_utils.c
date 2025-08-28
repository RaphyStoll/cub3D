/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_filter_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 14:05:32 by blucken           #+#    #+#             */
/*   Updated: 2025/08/28 14:05:32 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

static double	calculate_vignette_factor(double dx, double dy, double max_dist,
					t_blur_lookup *lookup)
{
	double	distance_squared;
	double	distance;
	double	vignette_factor;

	distance_squared = dx * dx + dy * dy;
	distance = fast_sqrt(lookup, distance_squared);
	vignette_factor = distance / max_dist;
	if (vignette_factor > 1.0)
		vignette_factor = 1.0;
	
	return (vignette_factor);
}

static double	calculate_alpha(double vignette_factor, double radius,
					double inv_gradient)
{
	double	alpha;
	if (vignette_factor <= radius)
		alpha = 0.0;
	else
		alpha = (vignette_factor - radius) * inv_gradient;
	if (alpha > 1.0)
		alpha = 1.0;
	else if (alpha < 0.0)
		alpha = 0.0;
	return (alpha);
}

static int	alpha_to_color(double alpha)
{
	int	dark_color;

	dark_color = (int)(alpha * 255);
	if (dark_color > 255)
		dark_color = 255;
	return (dark_color << 24);
}

t_img	*allocate_filter_image(t_data *data)
{
	t_img	*filter;

	filter = malloc(sizeof(t_img));
	if (!filter)
		return (NULL);
	filter->img = mlx_new_image(data->mlx, data->img.width, data->img.height);
	if (!filter->img)
		return (safe_free((void **)&filter), NULL);
	filter->addr = mlx_get_data_addr(filter->img, &filter->bits_per_pixel,
			&filter->line_length, &filter->endian);
	filter->width = data->img.width;
	filter->height = data->img.height;
	return (filter);
}

void	fill_filter_pixel(t_img *filter, int x, int y, double radius,
			t_blur_calc *calc, t_blur_lookup *lookup)
{
	double	dx;
	double	dy;
	double	vignette_factor;
	double	alpha;
	int		dark_color;

	dx = x - calc->center_x;
	dy = y - calc->center_y;
	vignette_factor = calculate_vignette_factor(dx, dy, calc->max_distance,
		lookup);
	alpha = calculate_alpha(vignette_factor, radius, calc->inv_gradient);
	dark_color = alpha_to_color(alpha);
	((int *)filter->addr)[y * filter->width + x] = dark_color;
}

void	init_blur_lookup(t_data *data)
{
	int		i;
	double	value;
	double	max_distance_squared;

	data->blur_lookup.table_size = BLUR_LOOKUP_SIZE;
	data->blur_lookup.sqrt_table = malloc(sizeof(double) * BLUR_LOOKUP_SIZE);
	if (!data->blur_lookup.sqrt_table)
		return;
	max_distance_squared = 1000000.0;
	data->blur_lookup.scale_factor = max_distance_squared / (BLUR_LOOKUP_SIZE - 1);
	i = 0;
	while (i < BLUR_LOOKUP_SIZE)
	{
		value = i * data->blur_lookup.scale_factor;
		data->blur_lookup.sqrt_table[i] = sqrt(value);
		i++;
	}
}

void	cleanup_blur_lookup(t_data *data)
{
	if (data->blur_lookup.sqrt_table)
	{
		free(data->blur_lookup.sqrt_table);
		data->blur_lookup.sqrt_table = NULL;
	}
}

double	fast_sqrt(t_blur_lookup *lookup, double value)
{
	int		index;
	double	fraction;
	double	result;

	if (value <= 0.0)
		return (0.0);
	index = (int)(value / lookup->scale_factor);
	if (index >= lookup->table_size - 1)
		return (sqrt(value));
	
	fraction = (value / lookup->scale_factor) - index;
	result = lookup->sqrt_table[index] + 
			fraction * (lookup->sqrt_table[index + 1] - lookup->sqrt_table[index]);
	return (result);
}

void	init_blur_cache(t_data *data)
{
	int	i;

	data->blur_cache.current_frame = 0;
	data->blur_cache.enabled = true;
	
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
			mlx_destroy_image(data->mlx, data->blur_cache.entries[i].filter->img);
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
		if (data->blur_cache.entries[i].filter &&
			fabs(data->blur_cache.entries[i].radius - radius) < tolerance &&
			fabs(data->blur_cache.entries[i].gradient - gradient) < tolerance)
		{
			data->blur_cache.entries[i].last_used_frame = data->blur_cache.current_frame;
			return (data->blur_cache.entries[i].filter);
		}
		i++;
	}
	return (NULL);
}

void	cache_filter(t_data *data, double radius, double gradient, t_img *filter)
{
	int	i;
	int	oldest_index;
	int	oldest_frame;

	if (!data->blur_cache.enabled || !filter)
		return;
	i = 0;
	while (i < BLUR_CACHE_SIZE)
	{
		if (!data->blur_cache.entries[i].filter)
		{
			data->blur_cache.entries[i].radius = radius;
			data->blur_cache.entries[i].gradient = gradient;
			data->blur_cache.entries[i].filter = filter;
			data->blur_cache.entries[i].in_use = true;
			data->blur_cache.entries[i].last_used_frame = data->blur_cache.current_frame;
			return;
		}
		i++;
	}
	oldest_index = 0;
	oldest_frame = data->blur_cache.entries[0].last_used_frame;
	
	i = 1;
	while (i < BLUR_CACHE_SIZE)
	{
		if (data->blur_cache.entries[i].last_used_frame < oldest_frame)
		{
			oldest_frame = data->blur_cache.entries[i].last_used_frame;
			oldest_index = i;
		}
		i++;
	}
	if (data->blur_cache.entries[oldest_index].filter)
	{
		mlx_destroy_image(data->mlx, data->blur_cache.entries[oldest_index].filter->img);
		free(data->blur_cache.entries[oldest_index].filter);
	}
	data->blur_cache.entries[oldest_index].radius = radius;
	data->blur_cache.entries[oldest_index].gradient = gradient;
	data->blur_cache.entries[oldest_index].filter = filter;
	data->blur_cache.entries[oldest_index].in_use = true;
	data->blur_cache.entries[oldest_index].last_used_frame = data->blur_cache.current_frame;
}
