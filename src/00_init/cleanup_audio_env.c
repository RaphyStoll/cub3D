/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_audio_env.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 20:21:58 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 20:33:01 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "../../../libs/audio/audio_types.h"

void cleanup_audio_env	(t_data *data)
{
	if (!data)
		return ;
	if (!data->audio_initialized)
		return ;
	print_debug("Cleaning up audio environment...\n");
	data->sounds.ambient = 0;
	data->sounds.menu = 0;
	data->sounds.game_over = 0;
	data->sounds.door_closing = 0;
	data->sounds.door_opening = 0;
	data->sounds.src_ambient = 0;
	data->sounds.src_menu = 0;
	data->sounds.src_game_over = 0;
}
