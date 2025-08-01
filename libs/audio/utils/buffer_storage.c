/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buffer_storage.c                                   :+:      :+:    :+:   */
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

static void	update_buffer_count(t_audio_system *audio, int slot);
static bool	duplicate_file_path(t_sound_buffer *buffer, const char *file_path);
static void	set_buffer_loaded_state(t_sound_buffer *buffer, ALuint buffer_id);
static void	free_audio_data_if_needed(t_buffer_data *buf_data);

/**
 * @brief Store buffer information in audio system and finalize loading
 * @param audio Pointer to the audio system
 * @param slot Buffer slot index
 * @param buf_data Buffer data structure
 * 
 * Stores the buffer information in the audio system, updates counters,
 * and cleans up temporary data. This completes the buffer loading process.
 */
void	buffer_store_and_finalize(t_audio_system *audio, int slot,
			t_buffer_data *buf_data)
{
	if (!audio || !buf_data || slot < 0)
		return ;
	set_buffer_loaded_state(&audio->buffers[slot], buf_data->buffer_id);
	if (!duplicate_file_path(&audio->buffers[slot], buf_data->file_path))
		return ;
	update_buffer_count(audio, slot);
	free_audio_data_if_needed(buf_data);
}

/**
 * @brief Update buffer count if this is a new slot
 * @param audio Pointer to the audio system
 * @param slot Buffer slot index
 */
static void	update_buffer_count(t_audio_system *audio, int slot)
{
	if (slot == audio->buffer_count)
		audio->buffer_count++;
}

/**
 * @brief Duplicate file path string for buffer storage
 * @param buffer Pointer to the buffer
 * @param file_path File path to duplicate
 * @return true if successful, false otherwise
 */
static bool	duplicate_file_path(t_sound_buffer *buffer, const char *file_path)
{
	buffer->file_path = ft_strdup(file_path);
	if (!buffer->file_path)
	{
		ft_dprintf(2, "Error: Failed to duplicate file path\n");
		return (false);
	}
	return (true);
}

/**
 * @brief Set buffer loaded state and ID
 * @param buffer Pointer to the buffer
 * @param buffer_id OpenAL buffer ID
 */
static void	set_buffer_loaded_state(t_sound_buffer *buffer, ALuint buffer_id)
{
	buffer->buffer_id = buffer_id;
	buffer->loaded = true;
}

/**
 * @brief Free audio data if it exists
 * @param buf_data Buffer data structure
 */
static void	free_audio_data_if_needed(t_buffer_data *buf_data)
{
	if (buf_data->audio_data)
	{
		free(buf_data->audio_data);
		buf_data->audio_data = NULL;
	}
}
