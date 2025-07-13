/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mirror_system.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 14:05:00 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 14:02:09 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/types.h"
#include "../../includes/cub3d.h"
#include <math.h>

/**
 * @brief Improved mirror reflection system that correctly handles physics
 * 
 * @param data Game data
 * @param ray Ray structure
 * @param orig_player_x Original player x position
 * @param orig_player_y Original player y position
 * @return int 1 if reflection was handled, 0 if max reflections reached
 */
int	handle_mirror_reflection_improved(t_data *data, t_ray *ray,
		double orig_player_x, double orig_player_y)
{
	double	hit_x, hit_y;
	double	mirror_x, mirror_y;
	double	virtual_camera_x, virtual_camera_y;
	double	distance_to_mirror;
	
	if (ray->reflection_count >= MAX_REFLECTIONS)
		return (0);
	
	// Calculate exact hit point on mirror
	calculate_hit_point(ray, &hit_x, &hit_y);
	mirror_x = hit_x;
	mirror_y = hit_y;
	
	// Calculate distance from original player to mirror
	distance_to_mirror = sqrt((mirror_x - orig_player_x) * (mirror_x - orig_player_x) +
							  (mirror_y - orig_player_y) * (mirror_y - orig_player_y));
	
	// Add this distance to total
	ray->total_dist += distance_to_mirror;
	
	// Calculate virtual camera position (symmetric to player w.r.t. mirror)
	calculate_virtual_camera(orig_player_x, orig_player_y,
		mirror_x, mirror_y, ray->side,
		&virtual_camera_x, &virtual_camera_y);
	
	// Reflect the ray direction
	reflect_ray(ray, ray->side);
	
	// Move slightly away from mirror
	double epsilon = 0.001;
	if (ray->side == 0) // Vertical wall
		hit_x += epsilon * (ray->ray_dir_x > 0 ? 1 : -1);
	else // Horizontal wall
		hit_y += epsilon * (ray->ray_dir_y > 0 ? 1 : -1);
	
	// Increment reflection count
	ray->reflection_count++;
	
	// Reinitialize ray from reflection point
	init_dda_from_point(ray, hit_x, hit_y);
	
	return (1);
}
