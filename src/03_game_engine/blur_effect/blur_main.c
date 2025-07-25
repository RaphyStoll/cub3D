/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 20:28:08 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 21:07:41 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	apply_blur(t_data *data)
{
	double		radius;
	double		gradient;
	static bool	initialized = false;

	if (!data || !data->img.addr)
		return ;
	
	// Early exit si l'effet est vraiment minimal
	radius = data->blur_radius;
	gradient = data->blur_gradient;
	
	if (radius >= 1.0)  // Si radius couvre tout l'écran, pas d'effet
		return ;
	
	if (!initialized)
	{
		init_blur_params(data);
		init_blur_lookup(data);
		init_blur_cache(data);
		initialized = true;
	}
	
	// Réactiver le dirty flag pour optimiser
	if (!data->blur_dirty)
		return ;
	
	// Utiliser le cache pour optimiser
	if (data->blur_filter)
	{
		mlx_destroy_image(data->mlx, data->blur_filter->img);
		free(data->blur_filter);
		data->blur_filter = NULL;
	}
	
	data->blur_filter = create_blur_filter(data, radius, gradient);
	data->blur_dirty = false;
	
	if (data->blur_filter && data->blur_filter->addr)
	{
		process_blur_simd(data, data->blur_filter);
	}
}
