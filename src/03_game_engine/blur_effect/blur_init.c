/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 20:13:45 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 20:36:11 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_blur_params(t_data *data)
{
	if (!data)
		return ;
	// Valeurs par défaut pour un effet de vignette subtil
	data->blur_radius = 0.3;    // Commence l'effet à 30% du centre
	data->blur_gradient = 0.8;  // Transition douce
	data->blur_filter = NULL;
	data->blur_dirty = true; // Solution 5: Dirty flag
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
	
	// Cleanup des optimisations
	cleanup_blur_lookup(data);
	cleanup_blur_cache(data);
}

void	set_blur_params(t_data *data, double radius, double gradient)
{
	if (!data)
		return ;
	if (radius < 0.0)
		radius = 0.0;
	if (radius > 0.9)
		radius = 0.9;
	if (gradient < 0.01)
		gradient = 0.01;
	if (gradient > 1.0)
		gradient = 1.0;
	if (data->blur_radius != radius || data->blur_gradient != gradient)
	{
		data->blur_radius = radius;
		data->blur_gradient = gradient;
		data->blur_dirty = true; // Solution 5: Marquer comme dirty
	}
}
