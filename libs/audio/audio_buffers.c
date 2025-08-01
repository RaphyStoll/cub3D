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
static void	cleanup_buffer_resources(t_sound_buffer *buffer);
static void	reset_buffer_state(t_sound_buffer *buffer);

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

/**
 * @brief Validate parameters for audio loading
 * @param audio Pointer to the audio system
 * @param file_path Path to the audio file
 * @return true if valid, false otherwise
 */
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

/**
 * @brief Process audio file and create OpenAL buffer
 * @param buf_data Buffer data structure
 * @return true if successful, false otherwise
 */
static bool	process_audio_file(t_buffer_data *buf_data)
{
	if (!file_load_wav_data(buf_data))
		return (false);
	if (!buffer_create_and_populate(buf_data))
		return (false);
	return (true);
}

/**
 * @brief Finalize buffer loading and store in audio system
 * @param audio Pointer to the audio system
 * @param slot Buffer slot index
 * @param buf_data Buffer data structure
 */
static void	finalize_buffer_loading(t_audio_system *audio, int slot,
			t_buffer_data *buf_data)
{
	buffer_store_and_finalize(audio, slot, buf_data);
}

/**
 * @brief Log the result of buffer loading
 * @param file_path Path to the loaded file
 * @param slot Buffer slot index
 */
static void	log_loading_result(const char *file_path, int slot)
{
	ft_dprintf(1, "Loaded audio file: %s (buffer %d)\n", file_path, slot);
}

/**
 * @brief Unload a sound buffer and free its resources
 * @param audio Pointer to the audio system
 * @param buffer_index Index of the buffer to unload
 * 
 * Safely unloads a buffer by first validating the parameters,
 * then cleaning up OpenAL resources and freeing memory.
 */
void	audio_unload_sound(t_audio_system *audio, int buffer_index)
{
	t_sound_buffer	*buffer;

	if (!validate_unload_params(audio, buffer_index))
		return ;
	buffer = &audio->buffers[buffer_index];
	if (!buffer->loaded)
		return ;
	cleanup_buffer_resources(buffer);
	reset_buffer_state(buffer);
}

/**
 * @brief Unload all sound buffers and free their resources
 * @param audio Pointer to the audio system
 * 
 * Iterates through all buffers and unloads each one that is currently loaded.
 * Resets the buffer count to zero after completion.
 */
void	audio_unload_all_sounds(t_audio_system *audio)
{
	int	i;

	if (!audio || !audio->initialized)
		return ;
	i = 0;
	while (i < audio->buffer_count)
	{
		if (audio->buffers[i].loaded)
			audio_unload_sound(audio, i);
		i++;
	}
	audio->buffer_count = 0;
}

/**
 * @brief Validate parameters for buffer unloading
 * @param audio Pointer to the audio system
 * @param buffer_index Index of the buffer to validate
 * @return true if valid, false otherwise
 */
static bool	validate_unload_params(t_audio_system *audio, int buffer_index)
{
	if (!audio || !audio->initialized)
		return (false);
	if (buffer_index < 0 || buffer_index >= audio->buffer_count)
		return (false);
	return (true);
}

/**
 * @brief Clean up OpenAL resources for a buffer
 * @param buffer Pointer to the buffer to clean up
 */
static void	cleanup_buffer_resources(t_sound_buffer *buffer)
{
	alDeleteBuffers(1, &buffer->buffer_id);
	if (buffer->file_path)
	{
		free(buffer->file_path);
		buffer->file_path = NULL;
	}
}

/**
 * @brief Reset buffer state to initial values
 * @param buffer Pointer to the buffer to reset
 */
static void	reset_buffer_state(t_sound_buffer *buffer)
{
	buffer->buffer_id = 0;
	buffer->loaded = false;
}
