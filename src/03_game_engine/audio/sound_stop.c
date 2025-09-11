/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_stop.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 00:00:00 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 01:33:31 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "audio.h"

/**
 * @brief Stop a specific sound by its source index
 * @param data Pointer to the main data structure
 * @param source_index Index of the source to stop
 * @return true on success, false on error
 */
bool	sound_stop_source(t_data *data, int source_index)
{
	if (!data || !data->audio_initialized)
		return (false);
	return (audio_stop_source(&data->audio_system, source_index));
}

/**
 * @brief Stop the menu music
 * @param data Pointer to the main data structure
 * @return true on success, false on error
 */
bool	sound_stop_menu(t_data *data)
{
	if (!data || !data->audio_initialized)
		return (false);
	if (data->sounds.src_menu != -1)
		return (audio_stop_source(&data->audio_system, data->sounds.src_menu));
	return (true);
}

/**
 * @brief Stop the ambient sound
 * @param data Pointer to the main data structure
 * @return true on success, false on error
 */
bool	sound_stop_ambient(t_data *data)
{
	if (!data || !data->audio_initialized)
		return (false);
	if (data->sounds.src_ambient != -1)
		return (audio_stop_source(&data->audio_system,
				data->sounds.src_ambient));
	return (true);
}

/**
 * @brief Stop all player breathing sounds
 * @param data Pointer to the main data structure
 * @return true on success, false on error
 */
bool	sound_stop_breathing(t_data *data)
{
	bool	success;

	if (!data || !data->audio_initialized)
		return (false);
	success = true;
	if (data->sounds.p_breathing_slow != -1)
		success &= audio_stop_source(&data->audio_system,
				data->sounds.p_breathing_slow);
	if (data->sounds.p_breathing_medium != -1)
		success &= audio_stop_source(&data->audio_system,
				data->sounds.p_breathing_medium);
	if (data->sounds.p_breathing_fast != -1)
		success &= audio_stop_source(&data->audio_system,
				data->sounds.p_breathing_fast);
	return (success);
}
