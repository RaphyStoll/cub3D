/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 21:04:28 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 21:04:38 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "cub3d.h"
#include <math.h>
#include <stdbool.h>

static bool	handle_forward_backward(t_data *data);
static bool	handle_strafe(t_data *data);
static bool	handle_rotation(t_data *data);

/**
 * @brief Moves the player based on the current key states.
 * 
 * @param data Pointer to the game data structure.
 */
void	move_player(t_data *data)
{
	bool	moved;

	moved = false;
	moved = handle_forward_backward(data) || moved;
	moved = handle_strafe(data) || moved;
	moved = handle_rotation(data) || moved;
	if (moved)
		debug_player_position(data);
}

static bool	handle_forward_backward(t_data *data)
{
	bool	moved;

	moved = false;
	if (data->keys.w)
		moved = player_move_forward(data) || moved;
	if (data->keys.s)
		moved = player_move_backward(data) || moved;
	return (moved);
}

static bool	handle_strafe(t_data *data)
{
	bool	moved;

	moved = false;
	if (data->keys.a)
		moved = player_strafe_left(data) || moved;
	if (data->keys.d)
		moved = player_strafe_right(data) || moved;
	return (moved);
}

static bool	handle_rotation(t_data *data)
{
	bool	moved;

	moved = false;
	if (data->keys.left)
	{
		rotate_camera(data, -data->player.rotspeed);
		moved = true;
	}
	if (data->keys.right)
	{
		rotate_camera(data, data->player.rotspeed);
		moved = true;
	}
	return (moved);
}
