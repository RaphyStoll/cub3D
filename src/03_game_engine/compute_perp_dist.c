/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compute_perp_dist.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 21:03:54 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 14:02:09 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "cub3d.h"

/**
 * @brief Computes the perpendicular distance from the player to the wall
 * 
 * @param ray The ray structure containing ray information
 * @param player The player structure containing player information
 * @return double The perpendicular distance to the wall
 */
double	compute_perp_dist(t_ray *ray, t_player *player)
{
	double	perp_dist;
	double	final_total_dist;

	(void)player; // Unused parameter
	
	if (ray->side == 0)
		perp_dist = (ray->map_x - ray->ray_start_x
				+ (1 - ray->step_x) / 2.0) / ray->ray_dir_x;
	else
		perp_dist = (ray->map_y - ray->ray_start_y
				+ (1 - ray->step_y) / 2.0) / ray->ray_dir_y;
	
	// Ajouter la distance du dernier segment à la distance totale
	final_total_dist = ray->total_dist + perp_dist;
	
	ray->perp_wall_dist = final_total_dist;
	return (final_total_dist);
}
