/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_render.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 13:25:22 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 13:25:27 by blucken          ###   ########.fr       */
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
	//game_check_intro_music(data);
	render_3d(data);
	return (0);
}
