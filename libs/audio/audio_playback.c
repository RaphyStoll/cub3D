/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_playback.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 23:04:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/01 23:04:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "audio.h"
#include <stdio.h>

static bool	validate_source_index(t_audio_system *audio);
static void	update_source_state(t_audio_system *audio, bool playing);
static void	apply_3d_positioning(t_audio_system *audio);
static void	apply_audio_effects(t_audio_system *audio);

/**
 * @brief Play a sound from a source with optional 3D positioning and effects
 * @param audio Pointer to the audio system (contains t_sources *src with all params)
 * @return true if successful, false otherwise
 * 
 * Plays audio from the specified source with configurable positioning
 * and effects. All parameters are passed through audio->src structure
 * to respect the 4 variables per function limit of 42.
 */
bool	audio_play_source(t_audio_system *audio)
{
	ALint	source_state;
	ALuint	source_id;

	if (!validate_source_index(audio))
		return (false);
		
	source_id = audio->sources[audio->src->source_index].source_id;
	
	// Vérifier et arrêter si déjà en cours
	alGetSourcei(source_id, AL_SOURCE_STATE, &source_state);
	if (source_state == AL_PLAYING)
	{
		alSourceStop(source_id);
		alSourceRewind(source_id);
	}
	
	if (audio->sources[audio->src->source_index].is_3d)
		apply_3d_positioning(audio);
	apply_audio_effects(audio);
	alSourcePlay(source_id);
	update_source_state(audio, true);
	return (true);
}

/**
 * @brief Validate that a source index is valid and usable
 * @param audio Pointer to the audio system
 * @return true if valid, false otherwise
 */
static bool	validate_source_index(t_audio_system *audio)
{
	if (!audio)
		return (false);
	if (!audio->initialized)
		return (false);
	if (!audio->src)
		return (false);
	if (audio->src->source_index < 0)
		return (false);
	if (audio->src->source_index >= audio->source_count)
		return (false);
	if (!audio->sources[audio->src->source_index].in_use)
		return (false);
	return (true);
}

/**
 * @brief Update the internal playing state of a source
 * @param audio Pointer to the audio system
 * @param playing Whether the source is playing
 */
static void	update_source_state(t_audio_system *audio, bool playing)
{
	int	source_index;

	source_index = audio->src->source_index;
	audio->sources[source_index].playing = playing;
	audio->src->playing = playing;
	if (playing)
		printf("Playing source %d (buffer %d)\n", source_index,
			audio->sources[source_index].buffer_index);
	else
		printf("Stopped source %d\n", source_index);
}

/**
 * @brief Apply 3D positioning to a source
 * @param audio Pointer to the audio system
 */
static void	apply_3d_positioning(t_audio_system *audio)
{
	int		source_index;
	ALuint	source_id;

	source_index = audio->src->source_index;
	source_id = audio->sources[source_index].source_id;
	audio->sources[source_index].x = audio->src->x;
	audio->sources[source_index].y = audio->src->y;
	audio->sources[source_index].z = audio->src->z;
	alSource3f(source_id, AL_POSITION, audio->src->x, audio->src->y,
		audio->src->z);
}

/**
 * @brief Apply audio effects (volume, pitch, looping) to a source
 * @param audio Pointer to the audio system
 */
static void	apply_audio_effects(t_audio_system *audio)
{
	int		source_index;
	ALuint	source_id;
	float	volume;
	float	pitch;

	source_index = audio->src->source_index;
	source_id = audio->sources[source_index].source_id;
	volume = audio->src->volume;
	pitch = audio->src->pitch;
	if (volume < 0.0f)
		volume = 0.0f;
	if (volume > 1.0f)
		volume = 1.0f;
	if (pitch <= 0.0f)
		pitch = 1.0f;
	
	// S'assurer que la source est arrêtée avant la configuration
	alSourceStop(source_id);
	alSourceRewind(source_id);
	
	audio->sources[source_index].volume = volume;
	audio->sources[source_index].pitch = pitch;
	audio->sources[source_index].looping = audio->src->looping;
	
	// Configuration dans l'ordre optimal pour Linux
	alSourcei(source_id, AL_LOOPING, audio->src->looping ? AL_TRUE : AL_FALSE);
	alSourcef(source_id, AL_GAIN, volume);
	alSourcef(source_id, AL_PITCH, pitch);
}
