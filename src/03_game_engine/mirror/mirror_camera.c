/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mirror_camera.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 15:12:15 by blucken           #+#    #+#             */
/*   Updated: 2025/10/29 16:18:46 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// void	calculate_virtual_camera(double player_x, double player_y,
// 		double mirror_x, double mirror_y, int side,
// 		double *camera_x, double *camera_y)
// {
// 	if (side == 0)
// 	{
// 		*camera_x = 2 * mirror_x - player_x;
// 		*camera_y = player_y;
// 	}
// 	else
// 	{
// 		*camera_x = player_x;
// 		*camera_y = 2 * mirror_y - player_y;
// 	}
// }

// double	calculate_mirror_distance(double player_x, double player_y,
// 		double mirror_x, double mirror_y,
// 		double final_x, double final_y)
// {
// 	double	dist_to_mirror;
// 	double	dist_from_mirror;

// 	dist_to_mirror = sqrt((mirror_x - player_x) * (mirror_x - player_x)
// 			+ (mirror_y - player_y) * (mirror_y - player_y));
// 	dist_from_mirror = sqrt((final_x - mirror_x) * (final_x - mirror_x)
// 			+ (final_y - mirror_y) * (final_y - mirror_y));
// 	return (dist_to_mirror + dist_from_mirror);
// }
