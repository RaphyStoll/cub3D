/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 18:08:34 by blucken           #+#    #+#             */
/*   Updated: 2025/08/28 18:08:36 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
static double ennemy_distance_min(t_data *data)
{
	int		i;
	double	distance;
	double	distance_min;
	double	dx;
	double	dy;

	distance_min = 0.0;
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

void adjust_blur_ennemy_distance(t_data *data)
{
	if (data->death.isdead)
		return ;
	double distance = ennemy_distance_min(data);
	// dist entre 30 et 1
	// varier en fonctiond de ln
	data->blur_gradient = log(distance / 4);
	data->blur_gradient = 0.05 * distance + 1.5;
	if (data->blur_gradient > 3.0)
		data->blur_gradient = 3.0;
	if (data->blur_gradient < 1.50)
		data->blur_gradient = 1.50;
	//printf("Ennemy min dist : %.2f, grad : %.2f\n", distance, data->blur_gradient);
}
void	apply_blur(t_data *data)
{
	double		radius;
	double		gradient;
	static bool	initialized = false;

	data->blur_dirty = true;
	if (!data || !data->img.addr)
		return ;
	radius = data->blur_radius;
	gradient = data->blur_gradient;
	if (radius >= 1.0)
		return ;
	if (!initialized)
	{
		init_blur_params(data);
		init_blur_lookup(data);
		init_blur_cache(data);
		initialized = true;
	}
	adjust_blur_ennemy_distance(data);
	if (!data->blur_dirty)
		return ;
	if (data->blur_filter)
	{
		mlx_destroy_image(data->mlx, data->blur_filter->img);
		free(data->blur_filter);
		data->blur_filter = NULL;
	}
	data->blur_filter = create_blur_filter(data, radius, gradient);
	data->blur_dirty = false;
	if (data->blur_filter && data->blur_filter->addr)
		process_blur_simd(data, data->blur_filter);
}
