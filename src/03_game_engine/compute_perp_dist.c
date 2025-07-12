/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compute_perp_dist.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 20:16:39 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/12 20:17:56 by raphaelferr      ###   ########.fr       */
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

	if (ray->side == 0)
		perp_dist = (ray->map_x - player->pos_x
				+ (1 - ray->step_x) / 2.0) / ray->ray_dir_x;
	else
		perp_dist = (ray->map_y - player->pos_y
				+ (1 - ray->step_y) / 2.0) / ray->ray_dir_y;
	ray->perp_wall_dist = perp_dist;
	return (perp_dist);
}
