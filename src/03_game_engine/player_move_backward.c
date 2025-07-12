/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_move_backward.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 20:21:09 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/12 20:31:02 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "cub3d.h"
#include <stdbool.h>

static void	calculate_backward_movement(t_data *data, double *new_x,
				double *new_y);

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

static void	calculate_backward_movement(t_data *data, double *new_x,
			double *new_y)
{
	*new_x = data->player.pos_x - data->player.dir_x * data->player.movespeed;
	*new_y = data->player.pos_y - data->player.dir_y * data->player.movespeed;
}
