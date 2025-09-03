/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_audio.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 20:10:40 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/14 20:30:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	check_intro_music(t_data *data)
{
	if (data->intro_sound_id >= 0)
	{
		if (!data->audio_system.src || !data->audio_system.src->playing)
		{
			game_start_intro_music(data);
			printf_debug("Auto-starting intro music\n");
		}
	}
}
