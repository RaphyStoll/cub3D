/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_config_key.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:53:52 by blucken           #+#    #+#             */
/*   Updated: 2025/11/19 14:47:40 by raphalme         ###   ########.fr       */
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
	if (data->sounds.sound_enable == false)
		return ;
	if (keycode == KEY_P)
	{
		//TODO: trouver un moyen de vraiment stop tout les sons ou enlver la touche
		// etat acutel stop les son qui sont lancer (normal)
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
	if (keycode == KEY_TAB) //ok
	{
		data->keys.tab = true;
		data->tab_options_enable = !data->tab_options_enable;
	}
	else if (keycode == KEY_J) //ok
		data->keys.j = !data->keys.j;
	else if (keycode == KEY_H)// ne met pas on of le multithread
	{
		data->keys.h = !data->keys.h;
		data->is_mt = data->keys.h;
	}
	else if (keycode == KEY_M) //ok -> add lis des shortcuts
	{
		data->keys.m = !data->keys.m;
		data->minimap_enabled = !data->minimap_enabled;
	}
	else if (keycode == KEY_E)//ok -> add lis des shortcuts
	{
		data->keys.e = true;
		toggle_door(data);
	}
}

static void	config_key_01(const int keycode, t_data *data)
{
	if (keycode == KEY_ENTER)
		data->keys.enter = true;
	else if (keycode == KEY_V)// ?
		data->keys.v = true;
	else if (keycode == KEY_7) // ne modifie pas le gradient
		set_blur_params(data, data->blur_radius, data->blur_gradient - 0.02);
	else if (keycode == KEY_8) // ne modifie pas le gradient
		set_blur_params(data, data->blur_radius, data->blur_gradient + 0.02);
	else if (keycode == KEY_9)
		set_blur_params(data, data->blur_radius - 0.02, data->blur_gradient);
	else if (keycode == KEY_0)
		set_blur_params(data, data->blur_radius + 0.02, data->blur_gradient);
	else if (keycode == KEY_K) //ok
		data->aa.config.enabled = !data->aa.config.enabled;
	else if (keycode == KEY_L) // ok
		increment_intensity(data);
	if (DEBUG_MODE == 1)
	{
		if (keycode == KEY_N)// debug
			data->death.isdead = !data->death.isdead;
		if (keycode == KEY_B)
		{
			cleanup(data);
			exit(1); 
		}
	}
}
