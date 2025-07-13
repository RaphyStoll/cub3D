/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mirror_reflection.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 12:46:39 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 14:02:09 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/types.h"
#include "../../includes/cub3d.h"
#include <math.h>

/**
 * @brief Calculate reflection of a ray based on the side hit using proper physics
 * 
 * @param ray The ray structure to reflect
 * @param side The side of the wall hit (0 for x-side, 1 for y-side)
 */
static void	reflect_ray(t_ray *ray, int side)
{
	// Pour une réflexion physiquement correcte :
	// - Si on frappe un mur vertical (side == 0), on inverse la composante X
	// - Si on frappe un mur horizontal (side == 1), on inverse la composante Y
	// Cela respecte la loi : angle d'incidence = angle de réflexion
	
	if (side == 0) // Vertical wall (normal est horizontal)
	{
		ray->ray_dir_x = -ray->ray_dir_x; // Inverser X
		// ray->ray_dir_y reste inchangé
	}
	else // Horizontal wall (normal est vertical)
	{
		ray->ray_dir_y = -ray->ray_dir_y; // Inverser Y
		// ray->ray_dir_x reste inchangé
	}
}

/**
 * @brief Calculate the exact hit point coordinates on the current ray
 * 
 * @param ray The ray structure
 * @param hit_x Pointer to store the x coordinate of hit point
 * @param hit_y Pointer to store the y coordinate of hit point
 */
static void	calculate_hit_point(t_ray *ray, double *hit_x, double *hit_y)
{
	double	perp_wall_dist;
	
	// Calculate perpendicular distance to wall
	if (ray->side == 0) // Vertical wall
	{
		perp_wall_dist = (ray->map_x - ray->ray_start_x + (1 - ray->step_x) / 2.0) / ray->ray_dir_x;
	}
	else // Horizontal wall
	{
		perp_wall_dist = (ray->map_y - ray->ray_start_y + (1 - ray->step_y) / 2.0) / ray->ray_dir_y;
	}
	
	// Calculate exact hit point
	*hit_x = ray->ray_start_x + perp_wall_dist * ray->ray_dir_x;
	*hit_y = ray->ray_start_y + perp_wall_dist * ray->ray_dir_y;
	
	// Store the perpendicular distance for later use
	ray->perp_wall_dist = perp_wall_dist;
}

/**
 * @brief Handle mirror reflection
 * 
 * @param ray The ray structure
 * @param player The player structure
 * @return int 1 if reflection was performed, 0 if max reflections reached
 */
int	handle_mirror_reflection(t_ray *ray, const t_player *player)
{
	double	hit_x;
	double	hit_y;
	double	epsilon = 0.001;
	
	(void)player; // Unused parameter
	
	if (ray->reflection_count >= MAX_REFLECTIONS)
		return (0);
	
	// Calculate hit point
	calculate_hit_point(ray, &hit_x, &hit_y);
	
	// Ajouter la distance du segment actuel à la distance totale
	ray->total_dist += ray->perp_wall_dist;
	
	// Reflect the ray direction BEFORE moving the point
	reflect_ray(ray, ray->side);
	
	// Move slightly away from the wall in the direction of the reflected ray
	if (ray->side == 0) // Vertical wall
	{
		// Move in the direction of the reflected ray
		hit_x += epsilon * (ray->ray_dir_x > 0 ? 1 : -1);
	}
	else // Horizontal wall
	{
		// Move in the direction of the reflected ray
		hit_y += epsilon * (ray->ray_dir_y > 0 ? 1 : -1);
	}
	
	// Increment reflection count
	ray->reflection_count++;
	
	// Reinitialize ray from reflection point
	init_dda_from_point(ray, hit_x, hit_y);
	
	return (1);
}
