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
static bool	extract_wav_data_params(char *data, size_t data_size,
				t_wav_params *params);
static int	determine_openal_format(int channels, int bits_per_sample);
static int	find_chunk(char *data, size_t size, const char *chunk_id);

/**
 * @brief Validate WAV file header format and extract parameters
 * @param header WAV file header data (44 bytes - standard RIFF WAV minimum)
 * @param params Structure to store extracted parameters
 * @return true if valid WAV header, false otherwise
 * 
 * Validates the WAV file signature and extracts audio parameters
 * including channels, sample rate, bits per sample, and data size.
 * Updated to handle WAV files with variable chunk sizes and metadata.
 */
bool	wav_validate_and_parse(char *data, size_t data_size,
	t_wav_params *params)
{
	if (!data || !params || data_size < 44)
		return (false);
	if (!validate_wav_signature(data))
		return (false);
	if (!extract_wav_data_params(data, data_size, params))
		return (false);
	params->format = determine_openal_format(params->channels,
			params->bits_per_sample);
	return (true);
}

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

static bool	extract_wav_data_params(char *data, size_t data_size,
	t_wav_params *params)
{
	int	fmt_offset;
	int	data_offset;
	int	i;

	fmt_offset = find_chunk(data, data_size, "fmt ");
	if (fmt_offset < 0)
		return (ft_dprintf(2, "ERROR: fmt chunk not found\n"), false);
	params->channels = *(short *)(data + fmt_offset + 10);
	params->sample_rate = *(int *)(data + fmt_offset + 12);
	params->bits_per_sample = *(short *)(data + fmt_offset + 22);
	data_offset = find_chunk(data, data_size, "data");
	if (data_offset < 0)
		return (ft_dprintf(2, "ERROR: data chunk not found\n"), false);
	params->data_size = *(int *)(data + data_offset + 4);
	params->data_offset = data_offset + 8;
	ft_dprintf(1, "WAV raw data first 32 bytes (hex): ");
	i = 0;
	while (i < 32 && i < params->data_size)
	{
		ft_dprintf(1, "%02x ",
			((unsigned char*)(data + params->data_offset))[i]);
		i++;
	}
	ft_dprintf(1, "\n");
	return (true);
}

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

static int	find_chunk(char *data, size_t size, const char *chunk_id)
{
	size_t	i;

	i = 12;
	while (i + 8 <= size)
	{
		if (data[i] == chunk_id[0] && data[i + 1] == chunk_id[1]
			&& data[i + 2] == chunk_id[2] && data[i + 3] == chunk_id[3])
			return (i);
		i += 8 + *(int *)(data + i + 4);
		if (i % 2)
			i++;
	}
	return (-1);
}
