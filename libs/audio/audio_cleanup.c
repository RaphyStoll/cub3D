/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_cleanup.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 23:00:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/01 23:00:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "audio.h"
#include <stdio.h>
#include <stdlib.h>

static void	cleanup_audio_sources(t_audio_system *audio);
static void	cleanup_audio_buffers(t_audio_system *audio);
static void	cleanup_openal_context(t_audio_system *audio);
static void	reset_audio_system(t_audio_system *audio);

/**
 * @brief Clean up the audio system and free all resources
 * @param audio Pointer to the audio system
 * 
 * Stops all playing sounds, destroys all sources and buffers,
 * cleans up OpenAL context and device, and frees allocated memory.
 */
void	audio_cleanup(t_audio_system *audio)
{
	if (!audio || !audio->initialized)
		return ;
	print_debug("Cleaning up audio system...\n");
	cleanup_audio_sources(audio);
	cleanup_audio_buffers(audio);
	cleanup_openal_context(audio);
	reset_audio_system(audio);
	print_debug("Audio system cleaned up\n");
}

/**
 * @brief Stop and destroy all audio sources
 * @param audio Pointer to the audio system
 */
static void	cleanup_audio_sources(t_audio_system *audio)
{
	int	i;

	if (!audio->sources)
		return ;
	i = 0;
	while (i < audio->source_count)
	{
		if (audio->sources[i].in_use)
		{
			if (audio->sources[i].playing)
				alSourceStop(audio->sources[i].source_id);
			alDeleteSources(1, &audio->sources[i].source_id);
		}
		i++;
	}
	free(audio->sources);
	audio->sources = NULL;
}

/**
 * @brief Unload and destroy all audio buffers
 * @param audio Pointer to the audio system
 */
static void	cleanup_audio_buffers(t_audio_system *audio)
{
	int	i;

	if (!audio->buffers)
		return ;
	i = 0;
	while (i < audio->buffer_count)
	{
		if (audio->buffers[i].loaded)
		{
			alDeleteBuffers(1, &audio->buffers[i].buffer_id);
			if (audio->buffers[i].file_path)
			{
				free(audio->buffers[i].file_path);
				audio->buffers[i].file_path = NULL;
			}
		}
		i++;
	}
	free(audio->buffers);
	audio->buffers = NULL;
}

/**
 * @brief Clean up OpenAL context and device
 * @param audio Pointer to the audio system
 */
static void	cleanup_openal_context(t_audio_system *audio)
{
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

/**
 * @brief Reset audio system structure to initial state
 * @param audio Pointer to the audio system
 */
static void	reset_audio_system(t_audio_system *audio)
{
	audio->max_buffers = 0;
	audio->max_sources = 0;
	audio->buffer_count = 0;
	audio->source_count = 0;
	audio->master_volume = 0.0f;
	audio->enabled = false;
	audio->initialized = false;
	if (audio->src)
	{
		free(audio->src);
		audio->src = NULL;
	}
}
