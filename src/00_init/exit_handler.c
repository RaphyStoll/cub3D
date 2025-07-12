/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_handler.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:28:49 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/12 20:01:35 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "../../libs/render2d/render_2d.h"
#include "cub3d.h"

/**
 * @brief Handles the exit event of the game.
 * 
 * @param data game data structure
 * @return int default value
 */

int	exit_handler(t_data *data)
{
	cleanup(data);
	exit(0);
	return (0);
}
