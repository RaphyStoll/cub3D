/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 22:58:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/01 22:58:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "audio.h"
#include "../libft/includes/libft.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <unistd.h>

static bool	initialize_openal_context(t_audio_system *audio);
static bool	allocate_audio_resources(t_audio_system *audio);
static void	set_default_audio_settings(t_audio_system *audio);
static void	cleanup_on_failure(t_audio_system *audio);
/**
 * @brief Initialize the audio system
 * @param audio Pointer to the audio system structure
 * @param max_buffers Maximum number of sound buffers
 * @param max_sources Maximum number of sound sources
 * @return true if successful, false otherwise
 * 
 * Initializes OpenAL context, allocates memory for buffers and sources,
 * and sets up default audio parameters.
 */
bool	audio_init(t_audio_system *audio, int max_buffers, int max_sources)
{
	if (!audio)
		return (false);
	audio->max_buffers = max_buffers;
	audio->max_sources = max_sources;
	audio->buffer_count = 0;
	audio->source_count = 0;
	audio->device = NULL;
	audio->context = NULL;
	audio->buffers = NULL;
	audio->sources = NULL;
	audio->initialized = false;
	if (!initialize_openal_context(audio) || !allocate_audio_resources(audio))
	{
		cleanup_on_failure(audio);
		return (false);
	}
	set_default_audio_settings(audio);
	audio->initialized = true;
	printf("Audio system initialized: %d buffers, %d sources\n",
		max_buffers, max_sources);
	return (true);
}

/**
 * @brief Initialize OpenAL device and context
 * @param audio Pointer to the audio system
 * @return true if successful, false otherwise
 */
static bool	initialize_openal_context(t_audio_system *audio)
{
	audio->device = alcOpenDevice(NULL);
	if (!audio->device)
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to open OpenAL device\n");
		return (false);
	}
	audio->context = alcCreateContext((ALCdevice *)audio->device, NULL);
	if (!audio->context)
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to create OpenAL context\n");
		return (false);
	}
	if (!alcMakeContextCurrent((ALCcontext *)audio->context))
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to make OpenAL context\n");
		return (false);
	}
	return (true);
}

/**
 * @brief Allocate memory for audio buffers and sources
 * @param audio Pointer to the audio system
 * @return true if successful, false otherwise
 */
static bool	allocate_audio_resources(t_audio_system *audio)
{
	if (!audio)
		return false;
	audio->buffers = malloc(sizeof(t_sound_buffer) * audio->max_buffers);
	if (!audio->buffers)
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed malloc for buffers\n");
		return (false);
	}
	audio->sources = malloc(sizeof(t_sound_source) * audio->max_sources);
	if (!audio->sources)
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed malloc for sources\n");
		return (false);
	}
	max_buffer_setup(audio);
	max_sources_setup(audio);
	return (true);
}

/**
 * @brief Set default audio system settings
 * @param audio Pointer to the audio system
 */
static void	set_default_audio_settings(t_audio_system *audio)
{
	ALfloat	orientation[6];

	audio->master_volume = 1.0f;
	audio->enabled = true;
	alListenerf(AL_GAIN, audio->master_volume);
	alListener3f(AL_POSITION, 0.0f, 0.0f, 0.0f);
	alListener3f(AL_VELOCITY, 0.0f, 0.0f, 0.0f);
	orientation[0] = 0.0f;
	orientation[1] = 0.0f;
	orientation[2] = -1.0f;
	orientation[3] = 0.0f;
	orientation[4] = 1.0f;
	orientation[5] = 0.0f;
	alListenerfv(AL_ORIENTATION, orientation);
}

/**
 * @brief Clean up resources on initialization failure
 * @param audio Pointer to the audio system
 */
static void	cleanup_on_failure(t_audio_system *audio)
{
	if (audio)
	{
		if (audio->sources)
		{
			free(audio->sources);
			audio->sources = NULL;
		}
		if (audio->buffers)
		{
			free(audio->buffers);
			audio->buffers = NULL;
		}
		if (audio->context)
		{
			alcMakeContextCurrent(NULL);
			alcDestroyContext((ALCcontext *)audio->context);
			audio->context = NULL;
		}
		if (audio->device)
		{
			alcCloseDevice((ALCdevice *)audio->device);
			audio->device = NULL;
		}
	}
}
