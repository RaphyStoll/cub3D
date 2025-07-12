/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_render.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:28:29 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/12 19:59:52 by raphaelferr      ###   ########.fr       */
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
	render_3d(data);
	return (0);
}
