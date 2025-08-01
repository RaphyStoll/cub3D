/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_utils.c                                       :+:      :+:    :+:   */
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
#include <stdlib.h>

static bool	read_wav_header(FILE *file, char *header);
static bool	read_audio_data(FILE *file, char **data, int size);
static bool	allocate_audio_memory(char **data, int size);
static bool	process_wav_file(FILE *file, t_buffer_data *buf_data);

/**
 * @brief Load WAV file and populate buffer data structure
 * @param buf_data Buffer data structure to populate
 * @return true if successful, false otherwise
 * 
 * Opens a WAV file and delegates processing to specialized functions.
 * Single responsibility: file opening and delegation.
 */
bool	file_load_wav_data(t_buffer_data *buf_data)
{
	FILE	*file;
	bool	success;

	if (!buf_data || !buf_data->file_path)
		return (false);
	file = fopen(buf_data->file_path, "rb");
	if (!file)
	{
		ft_dprintf(2, "Error: Cannot open audio file %s\n",
			buf_data->file_path);
		return (false);
	}
	success = process_wav_file(file, buf_data);
	fclose(file);
	return (success);
}

/**
 * @brief Process WAV file content and extract audio data
 * @param file Opened file pointer
 * @param buf_data Buffer data structure to populate
 * @return true if successful, false otherwise
 * 
 * Single responsibility: WAV processing and data extraction.
 */
static bool	process_wav_file(FILE *file, t_buffer_data *buf_data)
{
	char			header[44];
	t_wav_params	params;

	if (!read_wav_header(file, header))
		return (false);
	if (!wav_validate_and_parse(header, &params))
	{
		ft_dprintf(2, "Error: Invalid WAV format in %s\n",
			buf_data->file_path);
		return (false);
	}
	buf_data->size = params.data_size;
	buf_data->frequency = params.sample_rate;
	buf_data->format = params.format;
	return (read_audio_data(file, &buf_data->audio_data, params.data_size));
}

/**
 * @brief Read WAV file header
 * @param file File pointer
 * @param header Buffer to store header data
 * @return true if successful, false otherwise
 */
static bool	read_wav_header(FILE *file, char *header)
{
	if (fread(header, 1, 44, file) != 44)
	{
		ft_dprintf(2, "Error: Invalid WAV header size\n");
		return (false);
	}
	return (true);
}

/**
 * @brief Read audio data from file
 * @param file File pointer
 * @param data Pointer to store audio data
 * @param size Size of data to read
 * @return true if successful, false otherwise
 */
static bool	read_audio_data(FILE *file, char **data, int size)
{
	if (!allocate_audio_memory(data, size))
		return (false);
	if (fread(*data, 1, size, file) != (size_t)size)
	{
		ft_dprintf(2, "Error: Failed to read audio data\n");
		free(*data);
		*data = NULL;
		return (false);
	}
	return (true);
}

/**
 * @brief Allocate memory for audio data
 * @param data Pointer to store allocated memory
 * @param size Size to allocate
 * @return true if successful, false otherwise
 */
static bool	allocate_audio_memory(char **data, int size)
{
	*data = malloc(size);
	if (!*data)
	{
		ft_dprintf(2, "Error: Memory allocation failed for audio data\n");
		return (false);
	}
	return (true);
}
