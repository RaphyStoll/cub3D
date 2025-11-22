/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prosses_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 00:10:01 by raphalme          #+#    #+#             */
/*   Updated: 2025/11/22 14:21:32 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	prosses_exit(t_data *data)
{
	sound_stop_menu(data);
	data->menu.sounds_loaded = false;
	if (data->sounds.sound_enable == true)
	{
		sound_play_one_shot(data,
			(t_sound_one_shot_args){.buffer_id = data->sounds.menu_select_exit,
			.volume = VOLUME_MENU_SELECT_EXIT, .is_3d = false, .out_src = NULL});
		usleep(SLEEP_EXIT);
	}
	cleanup(data);
	exit(0);
	return (true);
}
