/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_audio_player.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 20:31:02 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 20:34:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "../../../libs/audio/audio_types.h"

void cleanup_audio_player	(t_data *data)
{
	if (!data)
		return ;
	if (!data->audio_initialized)
		return ;
	print_debug("Cleaning up audio player...\n");
	data->sounds.p_footsteps = 0;
	data->sounds.p_breathing_slow = 0;
	data->sounds.p_breathing_medium = 0;
	data->sounds.p_breathing_fast = 0;
	data->sounds.p_heart = 0;
	data->sounds.src_p_breathing_slow = 0;
	data->sounds.src_p_breathing_medium = 0;
	data->sounds.src_p_breathing_fast = 0;
}
