/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_config_key.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:53:52 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 14:54:03 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	config_key_00(const int keycode, t_data *data);
static void	config_key_01(const int keycode, t_data *data);

void	config_key(const int keycode, t_data *data)
{
	config_key_00(keycode, data);
	config_key_01(keycode, data);
}

void	audio_key(int keycode, t_data *data)
{
	if ((keycode == KEY_KP_PLUS || keycode == KEY_PLUS)
		&& data->audio_volume < 1.0)
		data->audio_volume += 0.1;
	else if ((keycode == KEY_KP_MINUS || keycode == KEY_MINUS)
		&& data->audio_volume > 0.0)
		data->audio_volume -= 0.1;
	if (keycode == KEY_P)
	{
		printf("[debug] playng = %d\n", data->audio_system.src->playing);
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
	{
		if (data->audio_system.enabled)
			data->audio_system.enabled = false;
		else
			data->audio_system.enabled = true;
	}
}

static void	config_key_00(const int keycode, t_data *data)
{
	if (keycode == KEY_TAB)
		data->keys.tab = true;
	else if (keycode == KEY_J)
		data->keys.j = !data->keys.j;
	else if (keycode == KEY_K)
	{
		data->keys.k = !data->keys.k;
		data->is_mt = data->keys.k;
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
	if (keycode == KEY_ENTER && data->death.state == GAME_OVER)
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
	else if (keycode == KEY_J)
		increment_current_aa(data);
	else if (keycode == KEY_K)
		data->aa.config.enabled = !data->aa.config.enabled;
	else if (keycode == KEY_L)
		increment_intensity(data);
	else if (keycode == KEY_O)
		data->death.isdead = !data->death.isdead;
}
