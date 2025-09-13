/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prosses_game.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 00:10:18 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 10:28:12 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	prosses_game(t_data *data)
{
	sound_stop_menu(data);
	data->menu.sounds_loaded = false;
	sound_play_one_shot(data,
		(t_sound_one_shot_args){.buffer_id = data->sounds.menu_select_game,
		.volume = VOLUME_MENU_SELECT_GAME, .is_3d = false, .out_src = NULL});
	if (data->menu.sounds_loaded == false)
	{
		sound_play_loop(data,
			(t_sound_loop_args){.buffer_id = data->sounds.ambient,
			.volume = VOLUME_GAME_AMBIENT, .is_3d = false,
			.out_src = &data->sounds.src_menu});
		data->menu.sounds_loaded = true;
	}
	mlx_clear_window(data->mlx, data->win);
	mlx_hook(data->win, 2, 1L << 0, handle_key, data);
	mlx_hook(data->win, 3, 1L << 1, handle_key_release, data);
	mlx_hook(data->win, 17, 0, exit_handler, data);
	mlx_loop_hook(data->mlx, render_key, data);
	mlx_loop(data->mlx);
	return (true);
}
