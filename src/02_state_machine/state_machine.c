/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state_machine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 13:46:38 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/07 16:52:07 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	state_machine(t_data *data)
{
	if (data->state == MENU)
	{
		mlx_clear_window(data->mlx, data->win);
		if (data->menu.sounds_loaded == false)
		{
			sound_play_loop(data, (t_sound_loop_args){
				.buffer_id = data->sounds.menu,
				.volume = 1.0f,
				.is_3d = false,
				.out_src = &data->sounds.src_menu
			});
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
		mlx_hook(data->win, 3, 1L << 1, handle_key_release_menu, data);
		mlx_hook(data->win, 17, 0, exit_handler, data);
		mlx_loop(data->mlx);
		return (true);
	}
	else if (data->state == DEAD)
	{
		mlx_clear_window(data->mlx, data->win);
		if (!load_dead_screen(data))
			return (false);
		mlx_loop(data->mlx);
		return (true);
	}
	else if (data->state == GAME)
		{
			mlx_clear_window(data->mlx, data->win);
			if (!render_3d(data))
				return (false);
		}
	else if (data->state == OPTION)
	{
		mlx_clear_window(data->mlx, data->win);
		if (!load_options_menu(data))
			return (false);
		//TODO go to options
	}
	else if (data->state == EXIT)
	{
		exit_handler(data);
		return (true);
	}
	return (false);
}
