/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_strafe.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 19:57:48 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/12 22:59:57 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "cub3d.h"
#include <stdbool.h>

static bool	apply_strafe_movement(t_data *data, double new_x, double new_y);
static void	calculate_left_strafe(t_data *data, double *new_x, double *new_y);
static void	calculate_right_strafe(t_data *data, double *new_x, double *new_y);
static double	get_effective_speed(t_data *data);

/**
 * @brief Moves the player left (strafes) in the direction perpendicular
 * to their facing direction.
 *
 * @param data Pointer to the game data structure.
 * @return true if the player moved successfully, false otherwise.
 */
bool	player_strafe_left(t_data *data)
{
	double	new_x;
	double	new_y;

	calculate_left_strafe(data, &new_x, &new_y);
	return (apply_strafe_movement(data, new_x, new_y));
}

bool	player_strafe_right(t_data *data)
{
	double	new_x;
	double	new_y;

	calculate_right_strafe(data, &new_x, &new_y);
	return (apply_strafe_movement(data, new_x, new_y));
}

static void	calculate_left_strafe(t_data *data, double *new_x, double *new_y)
{
	double	effective_speed;

	effective_speed = get_effective_speed(data);
	*new_x = data->player.pos_x + data->player.dir_y * effective_speed;
	*new_y = data->player.pos_y - data->player.dir_x * effective_speed;
}

static void	calculate_right_strafe(t_data *data, double *new_x, double *new_y)
{
	double	effective_speed;

	effective_speed = get_effective_speed(data);
	*new_x = data->player.pos_x - data->player.dir_y * effective_speed;
	*new_y = data->player.pos_y + data->player.dir_x * effective_speed;
}

static bool	apply_strafe_movement(t_data *data, double new_x, double new_y)
{
	bool	moved;

	moved = false;
	if (is_valid_position(data, new_x, data->player.pos_y))
	{
		data->player.pos_x = new_x;
		moved = true;
	}
	if (is_valid_position(data, data->player.pos_x, new_y))
	{
		data->player.pos_y = new_y;
		moved = true;
	}
	return (moved);
}

/**
 * @brief Get the effective movement speed based on sprint state.
 *
 * @param data Pointer to the game data structure.
 * @return Effective movement speed (normal or sprinting).
 */
static double	get_effective_speed(t_data *data)
{
	if (data->keys.shift)
		return (data->player.movespeed * SPRINT_FACTOR);
	return (data->player.movespeed);
}
