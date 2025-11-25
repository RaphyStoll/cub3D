/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_checks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 14:33:27 by blucken           #+#    #+#             */
/*   Updated: 2025/11/25 15:59:41 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	door_blocks_ray(t_data *data, t_ray *ray);
static int	door_blocks_ray2(t_door_ray s);
static int	door_blocks_ray1(t_ray *ray, t_door_ray s);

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

static int	door_blocks_ray(t_data *data, t_ray *ray)
{
	t_door_ray	s;

	s.door_index = door_index_at(data, ray->map_x, ray->map_y);
	if (s.door_index < 0)
		return (1);
	s.open = data->doors[s.door_index].open_percentage;
	s.door_type = data->doors[s.door_index].door_type;
	if (s.open >= 0.99)
		return (0);
	if (s.open <= 0.0)
		return (1);
	return (door_blocks_ray1(ray, s));
}

static int	door_blocks_ray1(t_ray *ray, t_door_ray s)
{
	if (ray->side == 0)
	{
		s.dir_component = ray->ray_dir_x;
		if (fabs(s.dir_component) < 1e-6)
			return (1);
		s.dist = (ray->map_x - ray->ray_start_x
				+ (1 - ray->step_x) / 2.0) / s.dir_component;
	}
	else
	{
		s.dir_component = ray->ray_dir_y;
		if (fabs(s.dir_component) < 1e-6)
			return (1);
		s.dist = (ray->map_y - ray->ray_start_y
				+ (1 - ray->step_y) / 2.0) / s.dir_component;
	}
	s.hit_x = ray->ray_start_x + ray->ray_dir_x * s.dist;
	s.hit_y = ray->ray_start_y + ray->ray_dir_y * s.dist;
	if (ray->side == 0)
		s.impact_frac = s.hit_y - floor(s.hit_y);
	else
		s.impact_frac = s.hit_x - floor(s.hit_x);
	return (door_blocks_ray2(s));
}

static int	door_blocks_ray2(t_door_ray s)
{
	if (s.impact_frac < 0.0)
		s.impact_frac += 1.0;
	if (s.door_type == DOOR_TYPE_DOUBLE_HINGED)
	{
		s.movement = fmin(s.open, 1.0) * 0.5;
		s.double_left_limit = 0.5 - s.movement;
		s.double_right_limit = 0.5 + s. movement;
		if (s.double_left_limit < 0.0)
			s.double_left_limit = 0.0;
		if (s.double_right_limit > 1.0)
			s.double_right_limit = 1.0;
		if (s.impact_frac > s.double_left_limit
			&& s.impact_frac < s.double_right_limit)
			return (0);
		return (1);
	}
	s.blocked_width = 1.0 - s.open;
	if (s.blocked_width < 0.0)
		s.blocked_width = 0.0;
	if (s.impact_frac >= s.blocked_width)
		return (0);
	return (1);
}
