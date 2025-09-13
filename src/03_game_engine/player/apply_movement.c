/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   apply_movement.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 20:29:18 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/09/13 11:19:45 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "cub3d.h"
#include <stdbool.h>

/**
 * @brief Applies the movement to the player if the new position is valid.
 *
 * @param data Pointer to the game data structure.
 * @param new_x The new x-coordinate for the player.
 * @param new_y The new y-coordinate for the player.
 * @return true if the movement was applied, false otherwise.
 * @return false if the new position is invalid.
 */
bool	apply_movement(t_data *data, double new_x, double new_y)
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
