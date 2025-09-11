/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   select_menu.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 16:04:03 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 01:23:42 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	select_menu(t_data *data, bool up_or_down)
{
	if (up_or_down == UP)
	{
		if (data->menu.current_state == START_HOVER)
			data->menu.current_state = EXIT_HOVER;
		else if (data->menu.current_state == OPTION_HOVER)
			data->menu.current_state = START_HOVER;
		else if (data->menu.current_state == EXIT_HOVER)
			data->menu.current_state = OPTION_HOVER;
	}
	else if (up_or_down == DOWN)
	{
		if (data->menu.current_state == START_HOVER)
			data->menu.current_state = OPTION_HOVER;
		else if (data->menu.current_state == OPTION_HOVER)
			data->menu.current_state = EXIT_HOVER;
		else if (data->menu.current_state == EXIT_HOVER)
			data->menu.current_state = START_HOVER;
	}
	sound_play_one_shot(data, (t_sound_one_shot_args){
		.buffer_id = data->sounds.menu_switch,
		.volume = VOLUME_MENU_SWITCH,
		.is_3d = false,
		.out_src = NULL});
	state_machine(data);
}
