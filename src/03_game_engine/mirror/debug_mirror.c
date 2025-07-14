/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_mirror.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 14:57:13 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 15:01:17 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Print debug information for mirror reflections
 * 
 * @param ray The ray structure
 * @param x The x coordinate of the ray
 */
void	debug_mirror_ray(t_ray *ray, int x)
{
	static int debug_counter = 0;

	if (debug_counter % 100 == 0 && ray->reflection_count > 0)
	{
		printf_debug("DEBUG [x=%d]: reflections=%d, total_dist=%.2f, segment_dist=%.2f, final_wall=%c\n",
			x, ray->reflection_count, ray->total_dist, ray->segment_dist, ray->final_wall_type);
	}
	debug_counter++;
}

/**
 * @brief Print debug information for texture calculation
 * 
 * @param ray The ray structure
 * @param wall_x The calculated wall_x position
 * @param tex_x The calculated texture x coordinate
 */
void	debug_texture_calculation(t_ray *ray, double wall_x, int tex_x)
{
	static int debug_counter = 0;

	if (debug_counter % 200 == 0 && ray->reflection_count > 0)
	{
		printf_debug("TEXTURE [refl=%d]: wall_x=%.3f, tex_x=%d, segment_dist=%.2f, total_dist=%.2f\n",
			ray->reflection_count, wall_x, tex_x, ray->segment_dist, ray->total_dist);
	}
	debug_counter++;
}
