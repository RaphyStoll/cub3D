/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dr_wav_wrapper.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 14:35:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/04 14:35:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define DR_WAV_IMPLEMENTATION
#include "dr_wav.h"
#include "../audio.h"
#include "../audio_utils.h"
#include "../../../includes/utils.h"
#include <stdlib.h>

static bool	init_and_validate_wav(drwav *wav, const char *filepath);
static bool	allocate_and_read_samples(drwav *wav, drwav_int16 **sample_data,
				drwav_uint64 *total_samples);
static bool	determine_openal_format(drwav *wav, ALenum *format);
static void	print_debug_info(drwav *wav, drwav_int16 *sample_data,
				drwav_uint64 total_samples);

/**
 * @brief Load WAV file using dr_wav library
 * @param filepath Path to the WAV file
 * @param audio_data Pointer to store the loaded audio data
 * @param format Pointer to store the OpenAL format
 * @param frequency Pointer to store the sample rate
 * @param size Pointer to store the data size
 * @return true if successful, false otherwise
 * 
 * This function replaces our custom WAV parsing with the robust dr_wav library.
 * It handles all WAV formats and edge cases automatically.
 */
bool	drwav_load_wav_file(const char *filepath, void **audio_data,
						ALenum *format, ALsizei *frequency, ALsizei *size)
{
	drwav			wav;
	drwav_int16		*sample_data;
	drwav_uint64	total_samples;

	if (!filepath || !audio_data || !format || !frequency || !size)
		return (false);
	if (!init_and_validate_wav(&wav, filepath))
		return (false);
	if (!allocate_and_read_samples(&wav, &sample_data, &total_samples))
	{
		drwav_uninit(&wav);
		return (false);
	}
	if (!determine_openal_format(&wav, format))
	{
		free(sample_data);
		drwav_uninit(&wav);
		return (false);
	}
	print_debug_info(&wav, sample_data, total_samples);
	*audio_data = sample_data;
	*frequency = wav.sampleRate;
	*size = total_samples * sizeof(drwav_int16);
	ft_dprintf(1, "Successfully loaded WAV: format=%d, freq=%d, size=%d bytes\n",
		*format, *frequency, *size);
	drwav_uninit(&wav);
	return (true);
}

/**
 * @brief Initialize and validate WAV file
 * @param wav Pointer to drwav structure
 * @param filepath Path to the WAV file
 * @return true if successful, false otherwise
 */
static bool	init_and_validate_wav(drwav *wav, const char *filepath)
{
	if (!drwav_init_file(wav, filepath, NULL))
	{
		ft_dprintf(2, "ERROR: Failed to open WAV file: %s\n", filepath);
		return (false);
	}
	ft_dprintf(1, "WAV File Info: %u channels, %u Hz, %u bits\n",
		wav->channels, wav->sampleRate, wav->bitsPerSample);
	return (true);
}

/**
 * @brief Allocate memory and read audio samples
 * @param wav Pointer to drwav structure
 * @param sample_data Pointer to store allocated sample data
 * @param total_samples Pointer to store total sample count
 * @return true if successful, false otherwise
 */
static bool	allocate_and_read_samples(drwav *wav, drwav_int16 **sample_data,
				drwav_uint64 *total_samples)
{
	drwav_uint64	frames_read;

	*total_samples = wav->totalPCMFrameCount * wav->channels;
	*sample_data = malloc(*total_samples * sizeof(drwav_int16));
	if (!*sample_data)
	{
		ft_dprintf(2, "ERROR: Failed to allocate memory for audio data\n");
		return (false);
	}
	frames_read = drwav_read_pcm_frames_s16(wav, wav->totalPCMFrameCount,
			*sample_data);
	if (frames_read != wav->totalPCMFrameCount)
	{
		ft_dprintf(2, "WARNING: Read %llu frames, expected %llu\n",
			frames_read, wav->totalPCMFrameCount);
	}
	return (true);
}

/**
 * @brief Determine OpenAL format based on channel count
 * @param wav Pointer to drwav structure
 * @param format Pointer to store OpenAL format
 * @return true if supported format, false otherwise
 */
static bool	determine_openal_format(drwav *wav, ALenum *format)
{
	if (wav->channels == 1)
		*format = AL_FORMAT_MONO16;
	else if (wav->channels == 2)
		*format = AL_FORMAT_STEREO16;
	else
	{
		ft_dprintf(2, "ERROR: Unsupported channel count: %u\n", wav->channels);
		return (false);
	}
	return (true);
}

/**
 * @brief Print debug information about loaded WAV data
 * @param wav Pointer to drwav structure
 * @param sample_data Pointer to sample data
 * @param total_samples Total number of samples
 */
static void	print_debug_info(drwav *wav, drwav_int16 *sample_data,
				drwav_uint64 total_samples)
{
	int	i;

	ft_dprintf(1, "First 16 samples: ");
	i = 0;
	while (i < 16 && i < total_samples)
	{
		ft_dprintf(1, "%d ", sample_data[i]);
		i++;
	}
	ft_dprintf(1, "\n");
	(void)wav;
}
