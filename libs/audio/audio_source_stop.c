/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_source_stop.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 00:00:00 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/07 22:40:50 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "audio.h"
#include <stdio.h>

static bool	stop_source_playback(t_sound_source *source);
static void	reset_source_playback_state(t_sound_source *source);

/**
 * @brief Stop a specific audio source without destroying the buffer
 * @param audio Pointer to the audio system
 * @param source_index Index of the source to stop
 * @return true on success, false on error
 * 
 * This function stops the playback of a specific source while preserving
 * the buffer association, allowing the source to be restarted later.
 */
bool	audio_stop_source(t_audio_system *audio, int source_index)
{
	t_sound_source	*source;

	if (!audio || !audio->initialized)
		return (false);
	if (source_index < 0 || source_index >= audio->source_count)
		return (false);
	source = &audio->sources[source_index];
	if (!source->playing)
		return (true); // Already stopped
	if (!stop_source_playback(source))
		return (false);
	reset_source_playback_state(source);
	printf_debug("Stopped audio source %d (buffer preserved)\n", source_index);
	return (true);
}

/**
 * @brief Stop a source by its OpenAL source ID
 * @param audio Pointer to the audio system
 * @param source_id OpenAL source ID
 * @return true on success, false on error
 */
bool	audio_stop_source_by_id(t_audio_system *audio, ALuint source_id)
{
	int	i;

	if (!audio || !audio->initialized || source_id == 0)
		return (false);
	i = 0;
	while (i < audio->source_count)
	{
		if (audio->sources[i].source_id == source_id)
			return (audio_stop_source(audio, i));
		i++;
	}
	printf_debug("Warning: Source ID %u not found\n", source_id);
	return (false);
}

static bool	stop_source_playback(t_sound_source *source)
{
	ALenum	error;

	if (!source || source->source_id == 0)
		return (false);
	alSourceStop(source->source_id);
	error = alGetError();
	if (error != AL_NO_ERROR)
	{
		printf_debug("Error stopping audio source: %s\n",
			audio_get_error_string(error));
		return (false);
	}
	return (true);
}

static void	reset_source_playback_state(t_sound_source *source)
{
	// Reset only playback state, keep buffer association
	source->playing = false;
	// Note: We don't reset volume, pitch, position, or buffer_index
	// This allows the source to be restarted with the same settings
}
