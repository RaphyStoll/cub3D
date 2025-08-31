/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_rotation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 13:58:21 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 13:58:43 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "cub3d.h"
#include <math.h>

static void	rotate_direction_vector(t_data *data, double angle);
static void	rotate_plane_vector(t_data *data, double angle);
static void	apply_direction_rotation(t_data *data, double angle,
				double old_dir_x);
static void	apply_plane_rotation(t_data *data, double angle,
				double old_plane_x);

/**
 * @brief Rotates the camera view by a specified angle.
 *
 * @param data Pointer to the game data structure.
 * @param angle The angle (in radians) to rotate the camera.
 */
void	rotate_camera(t_data *data, double angle)
{
	rotate_direction_vector(data, angle);
	rotate_plane_vector(data, angle);
}

static void	rotate_direction_vector(t_data *data, double angle)
{
	double	old_dir_x;

	old_dir_x = data->player.dir_x;
	apply_direction_rotation(data, angle, old_dir_x);
}

static void	rotate_plane_vector(t_data *data, double angle)
{
	double	old_plane_x;

	old_plane_x = data->player.plane_x;
	apply_plane_rotation(data, angle, old_plane_x);
}

static void	apply_direction_rotation(t_data *data, double angle,
			double old_dir_x)
{
	data->player.dir_x = data->player.dir_x * cos(angle)
		- data->player.dir_y * sin(angle);
	data->player.dir_y = old_dir_x * sin(angle)
		+ data->player.dir_y * cos(angle);
}

static void	apply_plane_rotation(t_data *data, double angle, double old_plane_x)
{
	data->player.plane_x = data->player.plane_x * cos(angle)
		- data->player.plane_y * sin(angle);
	data->player.plane_y = old_plane_x * sin(angle)
		+ data->player.plane_y * cos(angle);
}
