/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_config_key.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:53:52 by blucken           #+#    #+#             */
/*   Updated: 2025/11/25 15:16:54 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	config_key_00(const int keycode, t_data *data);
static void	config_key_01(const int keycode, t_data *data);
static void	config_key_debug(const int keycode, t_data *data);

void	config_key(const int keycode, t_data *data)
{
	config_key_00(keycode, data);
	config_key_01(keycode, data);
	config_key_debug(keycode, data);
}

void	audio_key(int keycode, t_data *data)
{
	if (data->sounds.sound_enable == false)
		return ;
	if (keycode == KEY_P)
	{
		printf_debug("[debug] playng = %d\n", data->audio_system.src->playing);
		if (data->audio_system.src->playing)
		{
			data->audio_system.src->playing = false;
			audio_stop_all_sources(&data->audio_system);
			printf_debug("Audio source stopped\n");
		}
		else
			audio_play_source(&data->audio_system);
	}
	else if (keycode == KEY_O)
		data->audio_system.enabled = !data->audio_system.enabled;
}

static void	config_key_00(const int keycode, t_data *data)
{
	if (keycode == KEY_TAB)
	{
		data->keys.tab = true;
		data->tab_options_enable = !data->tab_options_enable;
	}
	else if (keycode == KEY_J)
		data->keys.j = !data->keys.j;
	else if (keycode == KEY_H)
	{
		data->keys.h = !data->keys.h;
		data->is_mt = data->keys.h;
	}
	else if (keycode == KEY_M)
	{
		data->keys.m = !data->keys.m;
		data->minimap_enabled = !data->minimap_enabled;
	}
	else if (keycode == KEY_E)
	{
		data->keys.e = true;
		toggle_door(data);
	}
}

static void	config_key_01(const int keycode, t_data *data)
{
	if (keycode == KEY_ENTER)
		data->keys.enter = true;
	else if (keycode == KEY_V)
		data->keys.v = true;
	else if (keycode == KEY_7)
		set_blur_params(data, data->blur_radius, data->blur_gradient - 0.02);
	else if (keycode == KEY_8)
		set_blur_params(data, data->blur_radius, data->blur_gradient + 0.02);
	else if (keycode == KEY_9)
		set_blur_params(data, data->blur_radius - 0.02, data->blur_gradient);
	else if (keycode == KEY_0)
		set_blur_params(data, data->blur_radius + 0.02, data->blur_gradient);
	else if (keycode == KEY_K)
	{
		data->aa.config.enabled = !data->aa.config.enabled;
		announce_aa(data);
	}
	else if (keycode == KEY_L)
		increment_current_aa(data);
	else if (keycode == KEY_I)
		increment_intensity(data);
}

static void	config_key_debug(const int keycode, t_data *data)
{
	if (DEBUG_MODE == 1)
	{
		if (keycode == KEY_N)
			data->death.isdead = true;
		if (keycode == KEY_B)
		{
			cleanup(data);
			exit(1);
		}
	}
}
