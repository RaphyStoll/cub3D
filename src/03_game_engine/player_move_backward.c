/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_move_backward.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 19:16:03 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 19:16:06 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "cub3d.h"
#include <stdbool.h>

static void		calculate_backward_movement(t_data *data, double *new_x,
					double *new_y);
static double	get_effective_speed(t_data *data);

/**
 * @brief Moves the player backward in the direction they are facing.
 *
 * @param data Pointer to the game data structure.
 * @return true if the player moved successfully, false otherwise.
 */
bool	player_move_backward(t_data *data)
{
	double	new_x;
	double	new_y;

	calculate_backward_movement(data, &new_x, &new_y);
	return (apply_movement(data, new_x, new_y));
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

static void	calculate_backward_movement(t_data *data, double *new_x,
			double *new_y)
{
	double	effective_speed;

	effective_speed = get_effective_speed(data);
	*new_x = data->player.pos_x - data->player.dir_x * effective_speed;
	*new_y = data->player.pos_y - data->player.dir_y * effective_speed;
}
