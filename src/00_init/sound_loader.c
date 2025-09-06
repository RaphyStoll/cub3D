/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_loader.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 16:29:50 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/03 21:01:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	load_player_sounds(t_data *data);
static bool	load_mob_sounds(t_data *data);
static bool	load_ambient_sounds(t_data *data);
static bool	load_ui_sounds(t_data *data);


bool	load_all_sounds(t_data *data)
{
	if (!data || !data->audio_initialized)
		return (false);
	if (!data->sounds.sound_enable || data->sounds.path == NULL)
		return (false);
	if (!load_ambient_sounds(data))
		return (false);
	if (!load_player_sounds(data))
		return (false);
	if (!load_mob_sounds(data))
		return (false);
	if (!load_ui_sounds(data))
		return (false);
	return (true);
}

static bool	load_ambient_sounds(t_data *data)
{
	return (load_sound_rel(data, "/env.wav",
		&data->sounds.ambient, ERROR_LOAD_AMBIENT));
}

static bool	load_player_sounds(t_data *data)
{
	if (!load_sound_rel(data, "/player/player_footsteps.wav",
		&data->sounds.p_footsteps, ERROR_LOAD_PLAYER_FOOTSTEPS))
		return (false);
	if (!load_sound_rel(data, "/player/breathing_slow.wav",
		&data->sounds.p_breathing_slow, ERROR_LOAD_PLAYER_BREATHING_SLOW))
		return (false);
	if (!load_sound_rel(data, "/player/breathing_medium.wav",
		&data->sounds.p_breathing_medium, ERROR_LOAD_PLAYER_BREATHING_MEDIUM))
		return (false);
	if (!load_sound_rel(data, "/player/breathing_fast.wav",
		&data->sounds.p_breathing_fast, ERROR_LOAD_PLAYER_BREATHING_FAST))
		return (false);
	if (!load_sound_rel(data, "/player/heart.wav",
		&data->sounds.p_heart, ERROR_LOAD_PLAYER_HEART))
		return (false);
	return (true);
}

static bool	load_mob_sounds(t_data *data)
{
	if (!load_sound_rel(data, "/mob/mob_footsteps.wav",
		&data->sounds.m_footsteps, ERROR_LOAD_MOB_FOOTSTEPS))
		return (false);
	if (!load_sound_rel(data, "/mob/mob_voices.wav",
		&data->sounds.m_voices, ERROR_LOAD_MOB_VOICES))
		return (false);
	return (true);
}

static bool	load_ui_sounds(t_data *data)
{
	if (!load_sound_rel(data, "/game_over.wav",
		&data->sounds.game_over, ERROR_LOAD_GAME_OVER))
		return (false);
	if (!load_sound_rel(data, "/menu.wav",
		&data->sounds.menu, ERROR_LOAD_MENU))
		return (false);
	return (true);
}
