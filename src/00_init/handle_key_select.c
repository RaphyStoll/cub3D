/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_key_select.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 12:00:00 by raphalme          #+#    #+#             */
/*   Updated: 2026/12/24 12:00:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	move_choice(t_data *data, int step);

int	handle_key_select(const int keycode, t_data *data)
{
	if (keycode == KEY_ESC)
	{
		data->state = MENU;
		state_machine(data);
	}
	else if (keycode == KEY_UP || keycode == KEY_W)
		move_choice(data, -1);
	else if (keycode == KEY_DOWN || keycode == KEY_S)
		move_choice(data, 1);
	else if (keycode == KEY_ENTER || keycode == KEY_E)
		replay_map(data);
	return (0);
}

int	handle_key_end(const int keycode, t_data *data)
{
	if (keycode == KEY_ESC)
		leave_game(data);
	else if (keycode == KEY_ENTER || keycode == KEY_E)
		replay_map(data);
	return (0);
}

static void	move_choice(t_data *data, int step)
{
	data->map_index = (data->map_index + step + data->map_count)
		% data->map_count;
	sound_play_one_shot(data, (t_sound_one_shot_args){
		.buffer_id = data->sounds.menu_switch,
		.volume = VOLUME_MENU_SWITCH,
		.is_3d = false,
		.out_src = NULL});
	draw_select(data);
}
