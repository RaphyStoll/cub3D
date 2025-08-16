/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_buffers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 22:56:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/02 23:59:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "audio.h"
#include "audio_utils.h"
#include "../../includes/utils.h"
#include <stdlib.h>

static bool	validate_load_params(t_audio_system *audio, const char *file_path);
static bool	process_audio_file(t_buffer_data *buf_data);
static void	finalize_buffer_loading(t_audio_system *audio, int slot,
				t_buffer_data *buf_data);
static void	log_loading_result(const char *file_path, int slot);
static bool	validate_unload_params(t_audio_system *audio, int buffer_index);

/**
 * @brief Load a sound file and create an OpenAL buffer
 * @param audio Pointer to the audio system
 * @param file_path Path to the audio file to load
 * @return Buffer index on success, -1 on error
 * 
 * Loads a WAV file into memory, creates an OpenAL buffer, and stores
 * it in the audio system's buffer array. Returns the buffer index
 * for later use with audio sources. Uses utility functions to respect
 * the 4-variable constraint.
 */
int	audio_load_sound(t_audio_system *audio, const char *file_path)
{
	t_buffer_data	buf_data;
	int				slot;

	if (!validate_load_params(audio, file_path))
		return (-1);
	slot = buffer_find_free_slot(audio);
	if (slot == -1)
	{
		ft_dprintf(2, "Error: Maximum number of audio buffers reached\n");
		return (-1);
	}
	ft_memset(&buf_data, 0, sizeof(t_buffer_data));
	buf_data.file_path = (char *)file_path;
	if (!process_audio_file(&buf_data))
		return (-1);
	finalize_buffer_loading(audio, slot, &buf_data);
	log_loading_result(file_path, slot);
	return (slot);
}

static bool	validate_load_params(t_audio_system *audio, const char *file_path)
{
	if (!audio)
		return (false);
	if (!audio->initialized)
		return (false);
	if (!file_path)
		return (false);
	return (true);
}

static bool	process_audio_file(t_buffer_data *buf_data)
{
	if (!file_load_wav_data(buf_data))
		return (false);
	if (!buffer_create_and_populate(buf_data))
		return (false);
	return (true);
}

static void	finalize_buffer_loading(t_audio_system *audio, int slot,
			t_buffer_data *buf_data)
{
	buffer_store_and_finalize(audio, slot, buf_data);
}

static void	log_loading_result(const char *file_path, int slot)
{
	ft_dprintf(1, "Loaded audio file: %s (buffer %d)\n", file_path, slot);
}
