/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 14:12:55 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 16:46:35 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	load_game(t_data *data)
{
	if (!DEBUG_PARSER)
		key_hook(data);
	else
		cleanup(data);
	return (render_3d(data));
}
