/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_mirror.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:11:41 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 15:12:28 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Print debug information for mirror reflections
 */
void	debug_mirror_ray(t_ray *ray, int x)
{
	static int	debug_counter = 0;

	if (debug_counter % 100 == 0 && ray->reflection_count > 0)
	{
		printf_debug("DEBUG [x=%d]: reflections=%d, total_dist=%.2f, \
			segment_dist=%.2f, final_wall=%c\n",
			x, ray->reflection_count, ray->total_dist,
			ray->segment_dist, ray->final_wall_type);
	}
	debug_counter++;
}

/**
 * @brief Print debug information for texture calculation
 */
void	debug_texture_calculation(t_ray *ray, double wall_x, int tex_x)
{
	static int	debug_counter = 0;

	if (debug_counter % 200 == 0 && ray->reflection_count > 0)
	{
		printf_debug("TEXTURE [refl=%d]: wall_x=%.3f, tex_x=%d, \
			segment_dist=%.2f, total_dist=%.2f\n",
			ray->reflection_count, wall_x, tex_x,
			ray->segment_dist, ray->total_dist);
	}
	debug_counter++;
}
