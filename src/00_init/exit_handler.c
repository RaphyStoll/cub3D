/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_handler.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:28:49 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/09/07 19:37:37 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "cub3d.h"

/**
 * @brief Handles the exit event of the game.
 * 
 * @param data game data structure
 * @return int default value
 */

int	exit_handler(t_data *data)
{
	data->state = EXIT;
	state_machine(data);
	return (0);
}
