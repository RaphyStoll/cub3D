/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_alpha.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 19:14:11 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 19:31:56 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Calculate the alpha blend factor for minimap edge fading
 *
 * Determines the appropriate alpha factor based on distance from center
 * to create a smooth fade at the edges of the circular minimap.
 *
 * @param color The color with alpha component
 * @return double Final alpha value for blending
 */
double	get_alpha_from_color(int color)
{
	return (((color >> 24) & 0xFF) / 255.0);
}
