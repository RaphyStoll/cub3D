/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_sources.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 23:02:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/01 23:02:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "audio.h"
#include <stdio.h>
#include <stdlib.h>

static int	find_free_source_slot(t_audio_system *audio);
static int	recycle_finished_source(t_audio_system *audio);
static bool	create_openal_source(t_sound_source *source);
static void	configure_source_properties(t_sound_source *source, bool is_3d);
static void	setup_source_defaults(t_sound_source *source, int buffer_index);

/**
 * @brief Create a new audio source
 * @param audio Pointer to the audio system
 * @param buffer_index Index of the buffer to attach to this source
 * @param is_3d Whether this source should use 3D positioning
 * @return Source index on success, -1 on error
 * 
 * Creates a new OpenAL source and associates it with a loaded buffer.
 * The source can be configured for 2D or 3D audio positioning.
 */
int	audio_create_source(t_audio_system *audio, int buffer_index, bool is_3d)
{
	int	source_slot;

	if (!audio || !audio->initialized)
		return (-1);
	if (buffer_index < 0 || buffer_index >= audio->buffer_count)
		return (-1);
	if (!audio->buffers[buffer_index].loaded)
		return (-1);
	source_slot = find_free_source_slot(audio);
	if (source_slot == -1)
	{
		printf_debug("Error: Maximum number of audio sources reached\n");
		return (-1);
	}
	if (!create_openal_source(&audio->sources[source_slot]))
		return (-1);
	configure_source_properties(&audio->sources[source_slot], is_3d);
	setup_source_defaults(&audio->sources[source_slot], buffer_index);
	alSourcei(audio->sources[source_slot].source_id, AL_BUFFER,
		audio->buffers[buffer_index].buffer_id);
	if (source_slot == audio->source_count)
		audio->source_count++;
	return (source_slot);
}

static int	find_free_source_slot(t_audio_system *audio)
{
	int	slot;

	slot = 0;
	while (slot < audio->source_count && audio->sources[slot].in_use)
		slot++;
	if (slot >= audio->max_sources)
		return (recycle_finished_source(audio));
	return (slot);
}

/* A one shot sound keeps its slot once played: reuse it when none is left. */
static int	recycle_finished_source(t_audio_system *audio)
{
	ALint	state;
	int		slot;

	slot = -1;
	while (++slot < audio->source_count)
	{
		state = AL_PLAYING;
		alGetSourcei(audio->sources[slot].source_id, AL_SOURCE_STATE, &state);
		if (state == AL_STOPPED && !audio->sources[slot].looping)
		{
			alDeleteSources(1, &audio->sources[slot].source_id);
			audio->sources[slot].in_use = false;
			return (slot);
		}
	}
	return (-1);
}

static bool	create_openal_source(t_sound_source *source)
{
	ALenum	error;

	alGenSources(1, &source->source_id);
	error = alGetError();
	if (error != AL_NO_ERROR)
	{
		printf_debug("Error creating audio source: %s\n",
			audio_get_error_string(error));
		return (false);
	}
	return (true);
}

static void	configure_source_properties(t_sound_source *source, bool is_3d)
{
	source->is_3d = is_3d;
	if (is_3d)
	{
		alSourcef(source->source_id, AL_ROLLOFF_FACTOR, 1.0f);
		alSourcef(source->source_id, AL_REFERENCE_DISTANCE, 1.0f);
		alSourcef(source->source_id, AL_MAX_DISTANCE, 100.0f);
		alSourcei(source->source_id, AL_SOURCE_RELATIVE, AL_FALSE);
	}
	else
	{
		alSourcef(source->source_id, AL_ROLLOFF_FACTOR, 0.0f);
		alSourcei(source->source_id, AL_SOURCE_RELATIVE, AL_TRUE);
		alSource3f(source->source_id, AL_POSITION, 0.0f, 0.0f, 0.0f);
	}
	alSourcef(source->source_id, AL_MIN_GAIN, 0.0f);
	alSourcef(source->source_id, AL_MAX_GAIN, 1.0f);
	alSourcef(source->source_id, AL_CONE_INNER_ANGLE, 360.0f);
	alSourcef(source->source_id, AL_CONE_OUTER_ANGLE, 360.0f);
	alSourcef(source->source_id, AL_CONE_OUTER_GAIN, 1.0f);
}

static void	setup_source_defaults(t_sound_source *source, int buffer_index)
{
	source->in_use = true;
	source->playing = false;
	source->looping = false;
	source->buffer_index = buffer_index;
	source->x = 0.0f;
	source->y = 0.0f;
	source->z = 0.0f;
	source->volume = 1.0f;
	source->pitch = 1.0f;
	alSourcef(source->source_id, AL_GAIN, source->volume);
	alSourcef(source->source_id, AL_PITCH, source->pitch);
}
