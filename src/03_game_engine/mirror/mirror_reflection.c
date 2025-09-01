/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mirror_reflection.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:11:19 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 15:11:20 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Calculate reflection of a ray
 * 
 * @param ray The ray structure to reflect
 * @param side The side of the wall hit (0 for x-side, 1 for y-side)
 */
static void	reflect_ray(t_ray *ray, int side)
{
	if (side == 0)
		ray->ray_dir_x = -ray->ray_dir_x;
	else
		ray->ray_dir_y = -ray->ray_dir_y;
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

	if (ray->side == 0)
		perp_wall_dist = (ray->map_x - ray->ray_start_x
				+ (1 - ray->step_x) / 2.0) / ray->ray_dir_x;
	else
		perp_wall_dist = (ray->map_y - ray->ray_start_y
				+ (1 - ray->step_y) / 2.0) / ray->ray_dir_y;
	*hit_x = ray->ray_start_x + perp_wall_dist * ray->ray_dir_x;
	*hit_y = ray->ray_start_y + perp_wall_dist * ray->ray_dir_y;
	ray->perp_wall_dist = perp_wall_dist;
}

/**
 * @brief Handle mirror reflection
 * 
 * @param ray The ray structure
 * @param player The player structure
 * @return int 1 if reflection was performed, 0 if max reflections reached
 */
int	handle_mirror_reflection(t_ray *ray)
{
	double	hit_x;
	double	hit_y;

	if (ray->reflection_count >= MAX_REFLECTIONS)
		return (0);
	calculate_hit_point(ray, &hit_x, &hit_y);
	ray->total_dist += ray->perp_wall_dist;
	reflect_ray(ray, ray->side);
	if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0)
			hit_x += MIRROR_EPSILON;
		else
			hit_x -= MIRROR_EPSILON;
	}
	else
	{
		if (ray->ray_dir_y > 0)
			hit_y += MIRROR_EPSILON;
		else
			hit_y -= MIRROR_EPSILON;
	}
	ray->reflection_count++;
	return (init_dda_from_point(ray, hit_x, hit_y), 1);
}
