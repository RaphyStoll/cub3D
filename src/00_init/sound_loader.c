/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_loader.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 16:29:50 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 01:21:51 by raphalme         ###   ########.fr       */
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
	if (!load_footstep_sounds(data))
		return (false);
	return (true);
}

static bool	load_ambient_sounds(t_data *data)
{
	if (!load_sound_rel(data, "/Env.wav",
			&data->sounds.ambient, ERROR_LOAD_AMBIENT))
		return (false);
	if (!load_sound_rel(data, "/door/Close_door.wav",
			&data->sounds.door_closing, ERROR_LOAD_DOOR_CLOSING))
		return (false);
	if (!load_sound_rel(data, "/door/Open_door.wav",
			&data->sounds.door_opening, ERROR_LOAD_DOOR_OPENING))
		return (false);
	return (true);
}

static bool	load_player_sounds(t_data *data)
{
	if (!load_sound_rel(data, "/player/footsteps/Player_footsteps_1.wav",
			&data->sounds.p_footsteps, ERROR_LOAD_PLAYER_FOOTSTEPS))
		return (false);
	if (!load_sound_rel(data, "/player/Breating_slow.wav",
			&data->sounds.p_breathing_slow, ERROR_LOAD_PLAYER_BREATHING_SLOW))
		return (false);
	if (!load_sound_rel(data, "/player/Breating_medium.wav",
			&data->sounds.p_breathing_medium, ERROR_LOAD_PLAYER_BREATHING_MED))
		return (false);
	if (!load_sound_rel(data, "/player/Breating_fast.wav",
			&data->sounds.p_breathing_fast, ERROR_LOAD_PLAYER_BREATHING_FAST))
		return (false);
	if (!load_sound_rel(data, "/player/Heart.wav",
			&data->sounds.p_heart, ERROR_LOAD_PLAYER_HEART))
		return (false);
	return (true);
}

static bool	load_mob_sounds(t_data *data)
{
	if (!load_sound_rel(data, "/mob/Mob_footsteps.wav",
			&data->sounds.m_footsteps, ERROR_LOAD_MOB_FOOTSTEPS))
		return (false);
	if (!load_sound_rel(data, "/mob/Mob_voice.wav",
			&data->sounds.m_voices, ERROR_LOAD_MOB_VOICES))
		return (false);
	return (true);
}

static bool	load_ui_sounds(t_data *data)
{
	if (!load_sound_rel(data, "/Game_over.wav",
			&data->sounds.game_over, ERROR_LOAD_GAME_OVER))
		return (false);
	if (!load_sound_rel(data, "/Menu.wav",
			&data->sounds.menu, ERROR_LOAD_MENU))
		return (false);
	if (!load_sound_rel(data, "/Menu_effect.wav",
			&data->sounds.menu_switch, ERROR_LOAD_MENU_SWITCH))
		return (false);
	if (!load_sound_rel(data, "/Menu_start_game.wav",
			&data->sounds.menu_select_game, ERROR_LOAD_MENU_SELECT_GAME))
		return (false);
	if (!load_sound_rel(data, "/Menu_exit.wav",
			&data->sounds.menu_select_exit, ERROR_LOAD_MENU_SELECT_EXIT))
		return (false);
	if (!load_sound_rel(data, "/Menu_option.wav",
			&data->sounds.menu_select_option, ERROR_LOAD_MENU_SELECT_OPTION))
		return (false);
	return (true);
}
