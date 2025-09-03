/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_loader.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 16:29:50 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/03 16:43:39 by raphalme         ###   ########.fr       */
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

/*
 * Implémentations minimales:
 * - ambient: charge le son indiqué par A (data->sounds.path) dans sounds.ambient
 * - autres catégories: renvoient true pour l’instant (à étendre si nécessaire)
 */
static bool	load_ambient_sounds(t_data *data)
{
	data->sounds.ambient = audio_load_sound(&data->audio_system,
			ft_strjoin(data->sounds.path, "/env.wav"));
	if (data->sounds.ambient < 0)
		return (printf_debug(ERROR_LOAD_AMBIENT), false);
	return (true);
}

static bool	load_player_sounds(t_data *data)
{
	data->sounds.p_footsteps = audio_load_sound(&data->audio_system,
			ft_strjoin(data->sounds.path, "/player/player_footsteps.wav"));
	if (data->sounds.p_footsteps < 0)
		return (printf_debug(ERROR_LOAD_PLAYER_FOOTSTEPS), false);
	data->sounds.p_breathing_slow = audio_load_sound(&data->audio_system,
			ft_strjoin(data->sounds.path, "/player/breathing_slow.wav"));
	if (data->sounds.p_breathing_slow < 0)
		return (printf_debug(ERROR_LOAD_PLAYER_BREATHING_SLOW), 0);
	data->sounds.p_breathing_medium = audio_load_sound(&data->audio_system,
			ft_strjoin(data->sounds.path, "/player/breathing_medium.wav"));
	if (data->sounds.p_breathing_medium < 0)
		return (printf_debug(ERROR_LOAD_PLAYER_BREATHING_MEDIUM), 0);
	data->sounds.p_breathing_fast = audio_load_sound(&data->audio_system,
			ft_strjoin(data->sounds.path, "/player/breathing_fast.wav"));
	if (data->sounds.p_breathing_fast < 0)
		return (printf_debug(ERROR_LOAD_PLAYER_BREATHING_FAST), false);
	data->sounds.p_heart = audio_load_sound(&data->audio_system,
			ft_strjoin(data->sounds.path, "/player/heart.wav"));
	if (data->sounds.p_heart < 0)
		return (printf_debug(ERROR_LOAD_PLAYER_HEART), false);
	return (true);
}

static bool	load_mob_sounds(t_data *data)
{
	data->sounds.m_footsteps = audio_load_sound(&data->audio_system,
			ft_strjoin(data->sounds.path, "/mob/mob_footsteps.wav"));
	if (data->sounds.m_footsteps < 0)
		return (printf_debug(ERROR_LOAD_MOB_FOOTSTEPS), false);
	data->sounds.m_voices = audio_load_sound(&data->audio_system,
			ft_strjoin(data->sounds.path, "/mob/mob_voices.wav"));
	if (data->sounds.m_voices < 0)
		return (printf_debug(ERROR_LOAD_MOB_VOICES), false);
	return (true);
}

static bool	load_ui_sounds(t_data *data)
{
	data->sounds.game_over = audio_load_sound(&data->audio_system,
			ft_strjoin(data->sounds.path, "/game_over.wav"));
	if (data->sounds.game_over < 0)
		return (printf_debug(ERROR_LOAD_GAME_OVER), false);
	data->sounds.menu = audio_load_sound(&data->audio_system,
			ft_strjoin(data->sounds.path, "/menu.wav"));
	if (data->sounds.menu < 0)
		return (printf_debug(ERROR_LOAD_MENU), false);
	return (true);
}
