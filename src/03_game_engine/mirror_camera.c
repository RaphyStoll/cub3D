/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mirror_camera.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 14:00:00 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 14:02:09 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/types.h"
#include "../../includes/cub3d.h"
#include <math.h>

/**
 * @brief Calculate the virtual camera position for mirror reflection
 * 
 * @param player_x Player's x position
 * @param player_y Player's y position
 * @param mirror_x Mirror's x position
 * @param mirror_y Mirror's y position
 * @param side Mirror's side (0 for vertical, 1 for horizontal)
 * @param camera_x Pointer to store virtual camera x position
 * @param camera_y Pointer to store virtual camera y position
 */
void	calculate_virtual_camera(double player_x, double player_y,
		double mirror_x, double mirror_y, int side,
		double *camera_x, double *camera_y)
{
	if (side == 0) // Vertical mirror
	{
		// La caméra virtuelle est symétrique par rapport au miroir vertical
		*camera_x = 2 * mirror_x - player_x;
		*camera_y = player_y;
	}
	else // Horizontal mirror
	{
		// La caméra virtuelle est symétrique par rapport au miroir horizontal
		*camera_x = player_x;
		*camera_y = 2 * mirror_y - player_y;
	}
}

/**
 * @brief Calculate the correct distance for mirror reflection
 * 
 * @param player_x Player's x position
 * @param player_y Player's y position
 * @param mirror_x Mirror's x position
 * @param mirror_y Mirror's y position
 * @param final_x Final hit x position
 * @param final_y Final hit y position
 * @return double Total distance (player to mirror + mirror to final)
 */
double	calculate_mirror_distance(double player_x, double player_y,
		double mirror_x, double mirror_y,
		double final_x, double final_y)
{
	double	dist_to_mirror;
	double	dist_from_mirror;
	
	// Distance du joueur au miroir
	dist_to_mirror = sqrt((mirror_x - player_x) * (mirror_x - player_x) +
						  (mirror_y - player_y) * (mirror_y - player_y));
	
	// Distance du miroir au point final
	dist_from_mirror = sqrt((final_x - mirror_x) * (final_x - mirror_x) +
							(final_y - mirror_y) * (final_y - mirror_y));
	
	return (dist_to_mirror + dist_from_mirror);
}
