/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perform_dda.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 19:58:47 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/12 20:18:58 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/types.h"
#include <stdio.h>

static int	check_map_bounds(t_ray *ray, t_map *map);
static int	check_wall_hit(t_ray *ray, t_map *map);
static void	step_dda_algorithm(t_ray *ray);

/**
 * @brief Performs the DDA (Digital Differential Analyzer) algorithm to find
 *        the point of intersection between a ray and a wall.
 *
 * @param ray The ray structure containing ray information
 * @param map The map structure containing the game map information
 */
void	perform_dda(t_ray *ray, t_map *map)
{
	int	steps;

	steps = 0;
	while (ray->hit == 0)
	{
		steps++;
		if (steps > 100)
		{
			printf("DDA: too many steps, breaking\n");
			ray->hit = 1;
			break ;
		}
		step_dda_algorithm(ray);
		if (check_map_bounds(ray, map))
		{
			ray->hit = 1;
			break ;
		}
		if (check_wall_hit(ray, map))
			ray->hit = 1;
	}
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

static int	check_map_bounds(t_ray *ray, t_map *map)
{
	if (ray->map_x < 0 || ray->map_x >= map->width
		|| ray->map_y < 0 || ray->map_y >= map->height)
		return (1);
	return (0);
}

static int	check_wall_hit(t_ray *ray, t_map *map)
{
	char	cell;

	cell = map->grid[ray->map_y][ray->map_x];
	if (cell == '1')
		return (1);
	return (0);
}
