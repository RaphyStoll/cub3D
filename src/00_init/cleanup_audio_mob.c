/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_audio_mob.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 20:32:34 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 20:32:36 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "../../../libs/audio/audio_types.h"

void cleanup_audio_mob	(t_data *data)
{
	if (!data)
		return ;
	if (!data->audio_initialized)
		return ;
	print_debug("Cleaning up audio mob...\n");
	data->sounds.m_footsteps = 0;
	data->sounds.m_voices = 0;
}
