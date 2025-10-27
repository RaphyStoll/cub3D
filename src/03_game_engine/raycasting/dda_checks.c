/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_checks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 14:33:27 by blucken           #+#    #+#             */
/*   Updated: 2025/10/27 19:38:38 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	door_blocks_ray(t_data *data, t_ray *ray)
{
	int		door_index;
	double	open;
	double	dist;
	double	hit_x;
	double	hit_y;
	double	impact_frac;
	double	blocked_width;
	double	dir_component;

	door_index = door_index_at(data, ray->map_x, ray->map_y);
	if (door_index < 0)
		return (1);
	open = data->doors[door_index].open_percentage;
	if (open >= 0.99)
		return (0);
	if (open <= 0.0)
		return (1);
	if (ray->side == 0)
	{
		dir_component = ray->ray_dir_x;
		if (fabs(dir_component) < 1e-6)
			return (1);
		dist = (ray->map_x - ray->ray_start_x
			+ (1 - ray->step_x) / 2.0) / dir_component;
	}
	else
	{
		dir_component = ray->ray_dir_y;
		if (fabs(dir_component) < 1e-6)
			return (1);
		dist = (ray->map_y - ray->ray_start_y
			+ (1 - ray->step_y) / 2.0) / dir_component;
	}
	hit_x = ray->ray_start_x + ray->ray_dir_x * dist;
	hit_y = ray->ray_start_y + ray->ray_dir_y * dist;
	if (ray->side == 0)
		impact_frac = hit_y - floor(hit_y);
	else
		impact_frac = hit_x - floor(hit_x);
	if (impact_frac < 0.0)
		impact_frac += 1.0;
	blocked_width = 1.0 - open;
	if (blocked_width < 0.0)
		blocked_width = 0.0;
	if (impact_frac >= blocked_width)
		return (0);
	return (1);
}

int	check_map_bounds(t_ray *ray, t_data *data)
{
	if (ray->map_x < 0 || ray->map_x >= data->map.width
		|| ray->map_y < 0 || ray->map_y >= data->map.height)
		return (ray->hit = 1, 1);
	return (0);
}

int	check_wall_hit(t_ray *ray, t_data *data)
{
	char	cell;

	cell = data->map.grid[ray->map_y][ray->map_x];
	ray->hit_type = cell;
	if (cell == '1' || cell == 'M')
		return (1);
	if (cell == 'D')
	{
		if (is_door_passable(data, ray->map_x, ray->map_y))
			return (0);
		if (!door_blocks_ray(data, ray))
			return (0);
		return (1);
	}
	return (0);
}
