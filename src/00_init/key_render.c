/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_render.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 02:02:46 by blucken           #+#    #+#             */
/*   Updated: 2025/08/02 02:12:09 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "../../libs/render2d/render_2d.h"
#include "cub3d.h"

/**
 * @brief Renders the key states on the screen.
 * 
 * @param data game data structure
 * @return int default value
 */

int	render_key(t_data *data)
{
	game_check_intro_music(data);
	render_3d(data);
	return (0);
}
