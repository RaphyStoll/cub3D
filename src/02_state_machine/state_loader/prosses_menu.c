/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prosses_menu.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 00:11:17 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 00:11:20 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	prosses_menu(t_data *data)
{
	mlx_clear_window(data->mlx, data->win);
	if (data->menu.sounds_loaded == false)
	{
		sound_play_loop(data,
			(t_sound_loop_args){.buffer_id = data->sounds.menu,
			.volume = VOLUME_MENU, .is_3d = false,
			.out_src = &data->sounds.src_menu});
		data->menu.sounds_loaded = true;
	}
	if (!calculate_menu_positions(data))
		return (false);
	if (data->menu.current_state == START_HOVER)
		update_menu_display(data, START_HOVER);
	else if (data->menu.current_state == OPTION_HOVER)
		update_menu_display(data, OPTION_HOVER);
	else if (data->menu.current_state == EXIT_HOVER)
		update_menu_display(data, EXIT_HOVER);
	mlx_hook(data->win, 2, 1L << 0, handle_key_menu, data);
	mlx_hook(data->win, 17, 0, exit_handler, data);
	mlx_loop(data->mlx);
	return (true);
}
