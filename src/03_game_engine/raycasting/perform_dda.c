/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perform_dda.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:08:00 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 15:08:19 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/types.h"
#include "../../includes/cub3d.h"
#include <stdio.h>

static void	step_dda_algorithm(t_ray *ray);
static void	update_wall_distances(t_ray *ray);
static int	handle_mirror_hit(t_ray *ray, t_data *data, int *steps);
static void	handle_normal_wall_hit(t_ray *ray);

void	perform_dda(t_ray *ray, t_data *data, int steps, int total_steps)
{
	while (ray->hit == 0)
	{
		if (++steps > 100 || ++total_steps > 500)
		{
			ray->hit = 1;
			break ;
		}
		step_dda_algorithm(ray);
		if (check_map_bounds(ray, data))
			break ;
		if (check_wall_hit(ray, data))
		{
			if (ray->hit_type == 'M')
			{
				if (!handle_mirror_hit(ray, data, &steps))
					continue ;
				else
					break ;
			}
			handle_normal_wall_hit(ray);
			break ;
		}
	}
}

static void	update_wall_distances(t_ray *ray)
{
	if (ray->side == 0)
		ray->perp_wall_dist = (ray->map_x - ray->ray_start_x
				+ (1 - ray->step_x) / 2.0) / ray->ray_dir_x;
	else
		ray->perp_wall_dist = (ray->map_y - ray->ray_start_y
				+ (1 - ray->step_y) / 2.0) / ray->ray_dir_y;
	ray->segment_dist = ray->perp_wall_dist;
	ray->first_occluder_dist = ray->total_dist + ray->segment_dist;
}

static int	handle_mirror_hit(t_ray *ray, t_data *data, int *steps)
{
	(void)data;
	if (ray->first_occluder_dist == 0.0)
		update_wall_distances(ray);
	if (handle_mirror_reflection(ray))
	{
		*steps = 0;
		return (0);
	}
	else
	{
		ray->final_wall_type = 'M';
		ray->hit = 1;
		return (1);
	}
}

static void	handle_normal_wall_hit(t_ray *ray)
{
	ray->final_wall_type = ray->hit_type;
	if (ray->first_occluder_dist == 0.0)
		update_wall_distances(ray);
	ray->hit = 1;
}

static void	step_dda_algorithm(t_ray *ray)
{
	if (ray->side_dist_x < ray->side_dist_y)
	{
		ray->side_dist_x += ray->delta_dist_x;
		ray->map_x += ray->step_x;
		ray->side = 0;
	}
	else
	{
		ray->side_dist_y += ray->delta_dist_y;
		ray->map_y += ray->step_y;
		ray->side = 1;
	}
}
