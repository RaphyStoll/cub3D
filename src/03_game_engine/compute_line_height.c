/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compute_line_height.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 19:36:31 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/13 15:02:50 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "cub3d.h"

/**
 * @brief Computes the height of a line to be drawn on the screen.
 * 
 * @param perp_dist The perpendicular distance from the player to the wall.
 * @param screen_height The height of the screen.
 * @return int The height of the line to be drawn.
 */
int	compute_line_height(double perp_dist, int screen_height)
{
	if (perp_dist <= 0.0)
		return (screen_height);
	return ((int)(screen_height / perp_dist));
}
