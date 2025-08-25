/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perform_dda.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 13:58:44 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 18:58:49 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/types.h"
#include "../../includes/cub3d.h"
#include <stdio.h>

static int	check_map_bounds(t_ray *ray, t_data *data);
static int	check_wall_hit(t_ray *ray, t_data *data);
static void	step_dda_algorithm(t_ray *ray);

/**
 * @brief Performs the DDA (Digital Differential Analyzer) algorithm to find
 *        the point of intersection between a ray and a wall.
 *
 * @param ray The ray structure containing ray information
 * @param data The data structure containing the game map and player information
 */
void	perform_dda(t_ray *ray, t_data *data)
{
	int	steps;
	int	total_steps;

	steps = 0;
	total_steps = 0;
	while (ray->hit == 0)
	{
		steps++;
		total_steps++;
		if (steps > 100 || total_steps > 500)
		{
			printf_debug("DDA: too many steps (steps:%d, total:%d, reflections:%d), breaking\n", 
				steps, total_steps, ray->reflection_count);
			ray->hit = 1;
			break ;
		}
		step_dda_algorithm(ray);
		if (check_map_bounds(ray, data))
		{
			ray->hit = 1;
			break ;
		}
		if (check_wall_hit(ray, data))
		{
			if (ray->hit_type == 'M')
			{
				if (handle_mirror_reflection(ray, &data->player))
				{
					steps = 0;
					continue ;
				}
				else
				{
					ray->final_wall_type = 'M';
					ray->hit = 1;
				}
			}
			else
			{
				ray->final_wall_type = ray->hit_type;
				ray->hit = 1;
			}
		}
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

static int	check_map_bounds(t_ray *ray, t_data *data)
{
	if (ray->map_x < 0 || ray->map_x >= data->map.width
		|| ray->map_y < 0 || ray->map_y >= data->map.height)
		return (1);
	return (0);
}

static int	check_wall_hit(t_ray *ray, t_data *data)
{

		char cell = data->map.grid[ray->map_y][ray->map_x];
		ray->hit_type = cell;
		if (cell == '1' || cell == 'M')
			return (1);
		if (cell == 'D')
		{
			// Vérifie si la porte est ouverte
			if (is_door_passable(data, ray->map_x, ray->map_y))
			{
				// Porte ouverte, le rayon continue
				return (0);
			}
			// Porte fermée ou en animation, le rayon s'arrête
			return (1);
		}
		return (0);
}
