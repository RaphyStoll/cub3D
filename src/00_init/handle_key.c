/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_key.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 13:19:08 by blucken           #+#    #+#             */
/*   Updated: 2025/08/29 13:19:16 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "../../libs/render2d/render_2d.h"
#include "cub3d.h"


static void	move_key(const int keycode, t_data *data);
static void	arrow_keys(const int keycode, t_data *data);
static void	player_action_key(const int keycode, t_data *data);
static void	other_key(const int keycode, t_data *data);
static void audio_key(int keycode, t_data *data);

/**
 * @brief Handles key press events from the user and updates the keys structure
 * 
 * @param keycode number of the pressed key
 * @param data game data structure
 * @return int default value
 */

int	handle_key(const int keycode, t_data *data)
{
	if (DEBUG_MODE && DEBUG_KEY)
		ft_printf("keycode :%d\n", keycode);
	if (keycode == KEY_ESC)
		exit_handler(data);
	move_key(keycode, data);
	arrow_keys(keycode, data);
	player_action_key(keycode, data);
	other_key(keycode, data);
	audio_key(keycode, data);
	return (0);
}

static void	move_key(const int keycode, t_data *data)
{
	if (keycode == KEY_W)
		data->keys.w = true;
	else if (keycode == KEY_A)
		data->keys.a = true;
	else if (keycode == KEY_S)
		data->keys.s = true;
	else if (keycode == KEY_D)
		data->keys.d = true;
}

static void	arrow_keys(const int keycode, t_data *data)
{
	if (keycode == KEY_UP)
		data->keys.w = true;
	else if (keycode == KEY_RIGHT)
		data->keys.right = true;
	else if (keycode == KEY_DOWN)
		data->keys.s = true;
	else if (keycode == KEY_LEFT)
		data->keys.left = true;
}

static void	player_action_key(const int keycode, t_data *data)
{
	if (keycode == KEY_SPACE)
		data->keys.space = true;
	else if (keycode == KEY_SHIFT)
		data->keys.shift = true;
}

static void	other_key(const int keycode, t_data *data)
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
	else if (keycode == KEY_ENTER && data->death.state == GAME_OVER)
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

static void audio_key(int keycode, t_data *data)
{
	if (keycode == KEY_KP_PLUS || keycode == KEY_PLUS)
	{
		if (data->audio_volume < 1.0)
			data->audio_volume += 0.1;
	}
	else if (keycode == KEY_KP_MINUS || keycode == KEY_MINUS)
	{
		if (data->audio_volume > 0.0)
			data->audio_volume -= 0.1;
	}
	// met play ou pause sur les sond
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
		{
			audio_play_source(&data->audio_system);
			printf_debug("Audio source playing\n");
		}
	}
	else if (keycode == KEY_O)
	{
		if (data->audio_system.enabled)
			data->audio_system.enabled = false;
		else
			data->audio_system.enabled = true;
	}
}
