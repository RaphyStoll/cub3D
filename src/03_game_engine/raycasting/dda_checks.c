/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_checks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 14:33:27 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 14:33:31 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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
		return (1);
	}
	return (0);
}
