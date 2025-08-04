/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buffer_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 23:59:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/02 23:59:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../audio.h"
#include "../audio_utils.h"
#include "../../../includes/utils.h"
#include <stdlib.h>

static bool	allocate_buffer_memory(t_buffer_data *buf_data);
static bool	create_openal_buffer(t_buffer_data *buf_data);
static void	cleanup_buffer_data(t_buffer_data *buf_data);

/**
 * @brief Find a free slot in the audio buffer array
 * @param audio Pointer to the audio system
 * @return Free slot index, or -1 if no slot available
 * 
 * Searches for an available buffer slot in the audio system.
 * Returns the first free slot found or -1 if maximum capacity reached.
 */
int	buffer_find_free_slot(t_audio_system *audio)
{
	int	slot;

	if (!audio || !audio->initialized)
		return (-1);
	slot = 0;
	while (slot < audio->buffer_count && audio->buffers[slot].loaded)
		slot++;
	if (slot >= audio->max_buffers)
		return (-1);
	return (slot);
}

/**
 * @brief Create and populate an OpenAL buffer with audio data
 * @param buf_data Buffer data structure containing all necessary information
 * @return true if successful, false otherwise
 * 
 * Creates an OpenAL buffer, uploads the audio data, and handles
 * error checking. All parameters are consolidated in buf_data structure.
 */
bool	buffer_create_and_populate(t_buffer_data *buf_data)
{
	if (!buf_data || !buf_data->audio_data)
		return (false);
	if (!allocate_buffer_memory(buf_data))
		return (false);
	if (!create_openal_buffer(buf_data))
	{
		cleanup_buffer_data(buf_data);
		return (false);
	}
	return (true);
}

/**
 * @brief Allocate memory for buffer data storage
 * @param buf_data Buffer data structure
 * @return true if successful, false otherwise
 */
static bool	allocate_buffer_memory(t_buffer_data *buf_data)
{
	ALenum	error;

	alGenBuffers(1, &buf_data->buffer_id);
	error = alGetError();
	if (error != AL_NO_ERROR)
	{
		ft_dprintf(2, "Error generating audio buffer: %s\n",
			audio_get_error_string(error));
		return (false);
	}
	return (true);
}

/**
 * @brief Create OpenAL buffer and upload audio data
 * @param buf_data Buffer data structure
 * @return true if successful, false otherwise
 */
static bool	create_openal_buffer(t_buffer_data *buf_data)
{
	ALenum	error;

	// Affichage des informations de debug pour diagnostic
	ft_dprintf(1, "Creating OpenAL buffer: format=%d, size=%d, freq=%d\n",
		buf_data->format, buf_data->size, buf_data->frequency);

	// Debug : afficher les premiers octets du buffer audio
	ft_dprintf(1, "Audio buffer first 32 bytes (hex): ");
	for (int i = 0; i < 32 && i < buf_data->size; i++)
	{
		ft_dprintf(1, "%02x ", ((unsigned char*)buf_data->audio_data)[i]);
	}
	ft_dprintf(1, "\n");

	alBufferData(buf_data->buffer_id, buf_data->format, buf_data->audio_data,
		buf_data->size, buf_data->frequency);
	error = alGetError();
	if (error != AL_NO_ERROR)
	{
		ft_dprintf(2, "Error uploading audio data: %s\n",
			audio_get_error_string(error));
		ft_dprintf(2, "Buffer details: format=%d, size=%d, freq=%d\n",
			buf_data->format, buf_data->size, buf_data->frequency);
		alDeleteBuffers(1, &buf_data->buffer_id);
		return (false);
	}
	return (true);
}

/**
 * @brief Clean up buffer data and free resources
 * @param buf_data Buffer data structure to clean up
 */
static void	cleanup_buffer_data(t_buffer_data *buf_data)
{
	if (buf_data->audio_data)
	{
		free(buf_data->audio_data);
		buf_data->audio_data = NULL;
	}
}
