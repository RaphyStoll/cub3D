/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wav_utils.c                                        :+:      :+:    :+:   */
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
#include <stdio.h>

static bool	validate_wav_signature(char *header);
static void	extract_wav_data_params(char *header, t_wav_params *params);
static int	determine_openal_format(int channels, int bits_per_sample);

/**
 * @brief Validate WAV file header format and extract parameters
 * @param header WAV file header data (44 bytes - standard RIFF WAV minimum)
 * @param params Structure to store extracted parameters
 * @return true if valid WAV header, false otherwise
 * 
 * Validates the WAV file signature and extracts audio parameters
 * including channels, sample rate, bits per sample, and data size.
 * The 44-byte header is the minimal RIFF WAV format:
 * - RIFF signature (4 bytes)
 * - File size (4 bytes) 
 * - WAVE type (4 bytes)
 * - fmt chunk (24 bytes)
 * - data chunk header (8 bytes)
 */
bool	wav_validate_and_parse(char *header, t_wav_params *params)
{
	if (!header || !params)
		return (false);
	if (!validate_wav_signature(header))
		return (false);
	extract_wav_data_params(header, params);
	params->format = determine_openal_format(params->channels,
			params->bits_per_sample);
	return (true);
}

/**
 * @brief Validate WAV file signature
 * @param header WAV file header data
 * @return true if valid signature, false otherwise
 */
static bool	validate_wav_signature(char *header)
{
	if (header[0] != 'R' || header[1] != 'I' || header[2] != 'F'
		|| header[3] != 'F')
		return (false);
	if (header[8] != 'W' || header[9] != 'A' || header[10] != 'V'
		|| header[11] != 'E')
		return (false);
	if (header[12] != 'f' || header[13] != 'm' || header[14] != 't'
		|| header[15] != ' ')
		return (false);
	return (true);
}

/**
 * @brief Extract WAV data parameters from header
 * @param header WAV file header data
 * @param params Structure to store extracted parameters
 */
static void	extract_wav_data_params(char *header, t_wav_params *params)
{
	params->channels = *(short *)(header + 22);
	params->sample_rate = *(int *)(header + 24);
	params->bits_per_sample = *(short *)(header + 34);
	params->data_size = *(int *)(header + 40);
}

/**
 * @brief Determine OpenAL format based on audio parameters
 * @param channels Number of audio channels
 * @param bits_per_sample Bits per sample
 * @return OpenAL format constant
 */
static int	determine_openal_format(int channels, int bits_per_sample)
{
	if (channels == 1)
	{
		if (bits_per_sample == 8)
			return (AL_FORMAT_MONO8);
		return (AL_FORMAT_MONO16);
	}
	if (bits_per_sample == 8)
		return (AL_FORMAT_STEREO8);
	return (AL_FORMAT_STEREO16);
}
