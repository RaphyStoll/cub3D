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
#include <string.h>

static bool	initialize_openal_context(t_audio_system *audio, const char *device_name);
static bool	allocate_audio_resources(t_audio_system *audio);
static void	set_default_audio_settings(t_audio_system *audio);
static void	print_device_list(void);

bool	audio_init(t_audio_system *audio, int max_buf, int max_src, const char *dev)
{
	if (!audio)
		return (false);
	audio->max_buffers = max_buf;
	audio->max_sources = max_src;
	audio->buffer_count = 0;
	audio->source_count = 0;
	audio->device = NULL;
	audio->context = NULL;
	audio->buffers = NULL;
	audio->sources = NULL;
	audio->initialized = false;
	if (!initialize_openal_context(audio, dev))
		return (false);
	if (!allocate_audio_resources(audio))
	{
		audio_cleanup(audio);
		return (false);
	}
	set_default_audio_settings(audio);
	audio->initialized = true;
	printf("Audio system initialized: %d buffers, %d sources\n", max_buf, max_src);
	return (true);
}

static void	print_device_list(void)
{
	const ALCchar	*list;
	const ALCchar	*it;

	list = NULL;
	ft_dprintf(STDERR_FILENO, "[DEBUG] Available audio devices:\n");
	if (alcIsExtensionPresent(NULL, "ALC_ENUMERATE_ALL_EXT"))
		list = alcGetString(NULL, ALC_ALL_DEVICES_SPECIFIER);
	else if (alcIsExtensionPresent(NULL, "ALC_ENUMERATION_EXT"))
		list = alcGetString(NULL, ALC_DEVICE_SPECIFIER);
	if (!list)
		return ;
	it = list;
	while (*it)
	{
		ft_dprintf(STDERR_FILENO, "  - %s\n", it);
		it += strlen(it) + 1;
	}
}

static bool	initialize_openal_context(t_audio_system *audio, const char *dev)
{
	const ALCchar	*name;
	ALCenum			err;

	print_device_list();
	if (dev && *dev)
		audio->device = alcOpenDevice(dev);
	if (!audio->device)
		audio->device = alcOpenDevice(NULL);
	if (!audio->device)
	{
		ft_dprintf(STDERR_FILENO, "Error: OpenAL device open fail\n");
		return (false);
	}
	name = alcGetString(audio->device, ALC_DEVICE_SPECIFIER);
	ft_dprintf(STDERR_FILENO, "Info: Using audio device: %s\n", name ? name : "Unknown");
	audio->context = alcCreateContext((ALCdevice *)audio->device, NULL);
	if (!audio->context)
		return (ft_dprintf(STDERR_FILENO, "Error: Context create fail\n"), false);
	if (!alcMakeContextCurrent((ALCcontext *)audio->context))
		return (ft_dprintf(STDERR_FILENO, "Error: Make context current fail\n"), false);
	err = alGetError();
	if (err != AL_NO_ERROR)
		ft_dprintf(STDERR_FILENO, "[AUDIO] Warn: error after context: %d\n", err);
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
		return (false);
	audio->buffers = malloc(sizeof(t_sound_buffer) * audio->max_buffers);
	if (!audio->buffers)
	{
		ft_dprintf(STDERR_FILENO, "Error: malloc buffers\n");
		return (false);
	}
	audio->sources = malloc(sizeof(t_sound_source) * audio->max_sources);
	if (!audio->sources)
	{
		ft_dprintf(STDERR_FILENO, "Error: malloc sources\n");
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
	ALfloat	o[6];

	audio->master_volume = 1.0f;
	audio->enabled = true;
	alListenerf(AL_GAIN, audio->master_volume);
	alListener3f(AL_POSITION, 0.0f, 0.0f, 0.0f);
	alListener3f(AL_VELOCITY, 0.0f, 0.0f, 0.0f);
	o[0] = 0.0f;
	o[1] = 0.0f;
	o[2] = -1.0f;
	o[3] = 0.0f;
	o[4] = 1.0f;
	o[5] = 0.0f;
	alListenerfv(AL_ORIENTATION, o);
}
