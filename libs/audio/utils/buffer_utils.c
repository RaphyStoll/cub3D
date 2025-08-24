/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buffer_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 23:59:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/10 14:25:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../audio.h"
#include "../audio_utils.h"
#include "../../../includes/utils.h"
#include <stdlib.h>
#include <stdint.h>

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
 * @brief Debug function to dump PCM16 data from the buffer
 * @param buf_data Buffer data structure
 * 
 * This function analyzes the PCM16 data in the buffer and prints
 * out the first few frames, as well as min/max statistics for
 * amplitude. It also detects if the RIFF header is present.
 */
static void debug_dump_pcm16(const t_buffer_data *buf_data)
{
	int			frames_to_show;
	const int16_t	*samples;
	long		minv = 32767;
	long		maxv = -32768;
	long		acc = 0;
	int			total_samples;

	if (!buf_data || !buf_data->audio_data)
		return ;
	// Heuristique : si le buffer commence par 'R','I','F','F' => header présent (erreur)
	if (buf_data->size >= 4 && ((unsigned char*)buf_data->audio_data)[0] == 'R'
		&& ((unsigned char*)buf_data->audio_data)[1] == 'I'
		&& ((unsigned char*)buf_data->audio_data)[2] == 'F'
		&& ((unsigned char*)buf_data->audio_data)[3] == 'F')
		ft_dprintf(2, "[AUDIO][WARN] PCM data semble contenir l'entête RIFF !\n");
	if (buf_data->format != AL_FORMAT_MONO16 && buf_data->format != AL_FORMAT_STEREO16)
	{
		ft_dprintf(1, "[AUDIO][DEBUG] Dump PCM ignoré (format= %d pas 16-bit)\n", buf_data->format);
		return ;
	}
	samples = (const int16_t *)buf_data->audio_data;
	total_samples = buf_data->size / 2; // 2 bytes per sample
	frames_to_show = 16; // afficher 16 frames max
	if (buf_data->format == AL_FORMAT_STEREO16)
		frames_to_show = (frames_to_show * 2 <= total_samples) ? frames_to_show : total_samples / 2;
	else
		frames_to_show = (frames_to_show <= total_samples) ? frames_to_show : total_samples;
	if (buf_data->format == AL_FORMAT_STEREO16)
		ft_dprintf(1, "[AUDIO][DUMP] Premiers %d frames (stereo) :\n", frames_to_show);
	else if (buf_data->format == AL_FORMAT_MONO16)
		ft_dprintf(1, "[AUDIO][DUMP] Premiers %d frames (MONO) :\n", frames_to_show);
	else
		ft_dprintf(1, "[AUDIO][DUMP] isn't 16 bites format");
	for (int i = 0; i < frames_to_show; ++i)
	{
		if (buf_data->format == AL_FORMAT_STEREO16)
			ft_dprintf(1, "F%02d: L=%6d R=%6d\n", i, samples[i*2], samples[i*2+1]);
		else
			ft_dprintf(1, "F%02d: %6d\n", i, samples[i]);
	}
	int limit = total_samples < 2048 ? total_samples : 2048;
	for (int i = 0; i < limit; ++i)
	{
		long v = samples[i];
		if (v < minv) minv = v;
		if (v > maxv) maxv = v;
		acc += (v < 0 ? -v : v);
	}
	if (limit > 0)
		ft_dprintf(1, "[AUDIO][STATS] min=%ld max=%ld avg_abs=%ld over %d samples (%.2f%% amplitude utilisée)\n",
			minv, maxv, acc/limit, limit, (maxv - minv) / 655.35f);
}

/**
 * @brief Create OpenAL buffer and upload audio data
 * @param buf_data Buffer data structure
 * @return true if successful, false otherwise
 */
static bool	create_openal_buffer(t_buffer_data *buf_data)
{
	ALenum	error;

	ft_dprintf(1, "Creating OpenAL buffer: format=%d, size=%d, freq=%d\n",
		buf_data->format, buf_data->size, buf_data->frequency);
	ft_dprintf(1, "Audio buffer first 32 bytes (hex): ");
	for (int i = 0; i < 32 && i < buf_data->size; i++)
	{
		ft_dprintf(1, "%02x ", ((unsigned char*)buf_data->audio_data)[i]);
	}
	ft_dprintf(1, "\n");
	debug_dump_pcm16(buf_data);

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
