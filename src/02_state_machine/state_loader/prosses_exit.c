/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prosses_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 00:10:01 by raphalme          #+#    #+#             */
/*   Updated: 2025/11/22 16:04:53 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	prosses_exit(t_data *data)
{
	time_t			start_time;
	time_t			current_time;
	const size_t	sleep_exit_ms = SLEEP_EXIT / 1000;

	sound_stop_menu(data);
	data->menu.sounds_loaded = false;
	if (data->sounds.sound_enable == true)
	{
		sound_play_one_shot(data,
			(t_sound_one_shot_args){
			.buffer_id = data->sounds.menu_select_exit,
			.volume = VOLUME_MENU_SELECT_EXIT,
			.is_3d = false,
			.out_src = NULL});
		start_time = get_time_in_ms();
		current_time = start_time;
		while (current_time - start_time < (time_t)sleep_exit_ms)
			current_time = get_time_in_ms();
	}
	cleanup(data);
	exit(0);
	return (true);
}
